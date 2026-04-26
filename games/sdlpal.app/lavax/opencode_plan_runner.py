#!/usr/bin/env python3

from __future__ import annotations

import argparse
import hashlib
import subprocess
import sys
import time
from dataclasses import dataclass
from pathlib import Path
import re


HEADING_RE = re.compile(r"^(#{1,6})\s+(.*?)\s*$")
CHECKBOX_RE = re.compile(r"^\s*[-*]\s+\[(?P<state>[ xX])\]\s+(?P<text>.+?)\s*$")
BULLET_RE = re.compile(r"^\s*[-*]\s+(?P<text>.+?)\s*$")
NUMBER_RE = re.compile(r"^\s*\d+\.\s+(?P<text>.+?)\s*$")
DONE_MARKER = "AUTOMATION_DONE"
DEFERRED_GROUP_KEYWORDS = (
    "候选",
    "暂不启动",
    "超出当前范围",
    "长期",
    "以后",
)


@dataclass
class TaskItem:
    line_no: int
    text: str
    done: bool
    raw: str
    group: str | None


@dataclass
class SectionState:
    tasks: list[TaskItem]
    deferred_tasks: list[TaskItem]
    done_marker: bool

    @property
    def pending(self) -> list[TaskItem]:
        return [task for task in self.tasks if not task.done]

    @property
    def completed(self) -> bool:
        return not self.pending

    @property
    def active_group(self) -> str | None:
        if self.pending:
            return self.pending[0].group
        if self.tasks:
            return self.tasks[0].group
        return None


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def file_digest(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def extract_section_lines(text: str, heading_name: str) -> tuple[int, int, int, list[str]]:
    lines = text.splitlines()
    start = None
    level = None

    for idx, line in enumerate(lines):
        match = HEADING_RE.match(line)
        if not match:
            continue
        if match.group(2).strip() == heading_name:
            start = idx + 1
            level = len(match.group(1))
            break

    if start is None or level is None:
        raise ValueError(f"未找到标题: {heading_name}")

    end = len(lines)
    for idx in range(start, len(lines)):
        match = HEADING_RE.match(lines[idx])
        if match and len(match.group(1)) <= level:
            end = idx
            break

    return start, end, level, lines[start:end]


def is_deferred_group(heading_name: str | None) -> bool:
    if not heading_name:
        return False
    return any(keyword in heading_name for keyword in DEFERRED_GROUP_KEYWORDS)


def parse_next_steps(plan_path: Path, heading_name: str) -> SectionState:
    text = read_text(plan_path)
    start, _, level, section_lines = extract_section_lines(text, heading_name)

    in_code_block = False
    tasks: list[TaskItem] = []
    deferred_tasks: list[TaskItem] = []
    done_marker = False
    current_group: str | None = None
    current_group_deferred = False

    for rel_idx, line in enumerate(section_lines):
        stripped = line.strip()
        if stripped.startswith("```"):
            in_code_block = not in_code_block
            continue
        if in_code_block:
            continue
        heading_match = HEADING_RE.match(line)
        if heading_match:
            heading_level = len(heading_match.group(1))
            if heading_level == level + 1:
                current_group = heading_match.group(2).strip()
                current_group_deferred = is_deferred_group(current_group)
            continue
        if in_code_block or not stripped:
            continue
        if DONE_MARKER in stripped:
            done_marker = True
            continue

        line_no = start + rel_idx + 1
        indent = len(line) - len(line.lstrip(" "))
        if indent > 0:
            continue

        match = CHECKBOX_RE.match(line)
        if match:
            target = deferred_tasks if current_group_deferred else tasks
            target.append(
                TaskItem(
                    line_no=line_no,
                    text=match.group("text").strip(),
                    done=match.group("state").lower() == "x",
                    raw=line,
                    group=current_group,
                )
            )
            continue

        match = NUMBER_RE.match(line) or BULLET_RE.match(line)
        if match:
            target = deferred_tasks if current_group_deferred else tasks
            target.append(
                TaskItem(
                    line_no=line_no,
                    text=match.group("text").strip(),
                    done=False,
                    raw=line,
                    group=current_group,
                )
            )

    return SectionState(tasks=tasks, deferred_tasks=deferred_tasks, done_marker=done_marker)


def build_prompt(plan_path: Path, heading_name: str, state: SectionState, iteration: int) -> str:
    pending = state.pending
    first = pending[0].text if pending else "无"
    remaining = "\n".join(f"- {task.text}" for task in pending)
    active_group = state.active_group or heading_name

    return f"""
你正在自动执行一个 Markdown 计划文件中的任务。

计划文件: `{plan_path}`
目标章节: `## {heading_name}`
当前任务组: `### {active_group}`
当前迭代: {iteration}

未完成任务如下:
{remaining or '- 无'}

本轮只完成第一项未完成任务:
- {first}

执行要求:
1. 先阅读 `{plan_path}`，理解当前范围和边界。
2. 只推进 `## {heading_name}` 里当前任务组的第一项未完成任务，不要主动跳到范围外。
3. 允许修改代码、运行命令、生成资源、更新文档。
4. 完成后必须回写 `{plan_path}`:
   - 保留 `## {heading_name}` 现有的小节结构与说明文字
   - 当前任务组继续使用 Markdown checkbox 列表
   - 已完成项写成 `- [x] ...`
   - 未完成项写成 `- [ ] ...`
   - 如果当前任务组全部完成，可以保留或补上 `{DONE_MARKER}`，但不要因此忽略仍未完成的当前任务
5. 如果在执行中发现新的同阶段后续任务，优先追加到当前任务组，并标记为未完成。
6. 做完本轮任务后停止，不要继续第二项。

范围限制:
- 以 `{plan_path}` 当前描述为准
- 当前仅限客栈内部，不要推进到菜市场、十里坡、山神庙、仙灵岛等外部范围
- 如果章节里存在“候选”“暂不启动”之类的小节，保留它们，但不要把其中未完成项当成本轮目标
""".strip()


def run_opencode(
    workdir: Path,
    plan_path: Path,
    prompt: str,
    model: str | None,
    agent: str | None,
    auto_approve: bool,
    pure: bool,
) -> int:
    cmd = [
        "opencode",
        "run",
        "--dir",
        str(workdir),
        "-f",
        str(plan_path),
    ]

    if model:
        cmd.extend(["--model", model])
    if agent:
        cmd.extend(["--agent", agent])
    if auto_approve:
        cmd.append("--dangerously-skip-permissions")
    if pure:
        cmd.append("--pure")

    cmd.append(prompt)
    return subprocess.run(cmd, check=False).returncode


def main() -> int:
    parser = argparse.ArgumentParser(description="循环调用 opencode 执行 plan.md 中的下一步任务")
    parser.add_argument(
        "--plan",
        default="/home/netwan/myprojects/Lc-linux/games/sdlpal.app/lavax/plan.md",
        help="计划文件路径",
    )
    parser.add_argument(
        "--heading",
        default="下一步",
        help="要监控的标题名，默认是 '下一步'",
    )
    parser.add_argument(
        "--workdir",
        default="/home/netwan/myprojects/Lc-linux",
        help="opencode 执行目录",
    )
    parser.add_argument(
        "--model",
        default=None,
        help="传给 opencode 的 model，例如 openai/gpt-5",
    )
    parser.add_argument(
        "--agent",
        default=None,
        help="传给 opencode 的 agent",
    )
    parser.add_argument(
        "--max-iterations",
        type=int,
        default=20,
        help="最大循环次数",
    )
    parser.add_argument(
        "--stall-limit",
        type=int,
        default=3,
        help="连续无进展多少次后退出",
    )
    parser.add_argument(
        "--sleep-seconds",
        type=float,
        default=1.0,
        help="每轮之间的等待秒数",
    )
    parser.add_argument(
        "--auto-approve",
        action="store_true",
        help="给 opencode 加上 --dangerously-skip-permissions，适合无人值守",
    )
    parser.add_argument(
        "--pure",
        action="store_true",
        help="给 opencode 加上 --pure",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="只打印将要执行的首轮任务，不实际调用 opencode",
    )
    args = parser.parse_args()

    plan_path = Path(args.plan).resolve()
    workdir = Path(args.workdir).resolve()

    if not plan_path.exists():
        print(f"plan 文件不存在: {plan_path}", file=sys.stderr)
        return 2

    stall_count = 0
    last_digest = file_digest(plan_path)
    last_pending: list[str] = []

    for iteration in range(1, args.max_iterations + 1):
        state = parse_next_steps(plan_path, args.heading)

        if state.completed:
            print(f"所有任务已完成，退出。章节: {args.heading}")
            return 0

        pending = [task.text for task in state.pending]
        print(f"[{iteration}] 待处理任务数: {len(pending)}")
        if state.active_group:
            print(f"[{iteration}] 当前任务组: {state.active_group}")
        print(f"[{iteration}] 本轮目标: {pending[0]}")

        prompt = build_prompt(plan_path, args.heading, state, iteration)
        if args.dry_run:
            print(prompt)
            return 0

        code = run_opencode(
            workdir=workdir,
            plan_path=plan_path,
            prompt=prompt,
            model=args.model,
            agent=args.agent,
            auto_approve=args.auto_approve,
            pure=args.pure,
        )
        if code != 0:
            print(f"opencode 返回非 0: {code}", file=sys.stderr)
            return code

        new_digest = file_digest(plan_path)
        new_state = parse_next_steps(plan_path, args.heading)
        new_pending = [task.text for task in new_state.pending]

        if new_state.completed:
            print(f"任务已全部完成，退出。章节: {args.heading}")
            return 0

        if new_digest == last_digest and new_pending == last_pending:
            stall_count += 1
            print(f"[{iteration}] 未检测到进展，连续 {stall_count} 次")
        else:
            stall_count = 0

        if stall_count >= args.stall_limit:
            print("连续多轮无进展，停止自动循环。", file=sys.stderr)
            return 1

        last_digest = new_digest
        last_pending = new_pending
        time.sleep(args.sleep_seconds)

    print("达到最大迭代次数，停止。", file=sys.stderr)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
