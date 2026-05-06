#!/usr/bin/env python3

from collections import deque
from pathlib import Path
import struct


ROOT = Path(__file__).resolve().parent

FBP_W = 320
FBP_H = 200
SCREEN_W = 160
SCREEN_H = 128
STORY_FACE_W = 48
STORY_FACE_H = 52
MAP_CHARACTER_SCALE_NUM = 11
MAP_CHARACTER_SCALE_DEN = 10
STORY_ACTOR_W = 13
STORY_ACTOR_H = 35
STORY_ACTOR_FRAMES = 12
KITCHEN_SERVE_W = 20
KITCHEN_SERVE_H = 12
INN_NPC_W = 31
INN_NPC_H = 40
HALL_NPC_SOURCE_OBJECT_IDS = (57, 60, 61, 62, 63)
STORY_PLAYER_SPRITE_NUM = 2
STORY_PLAYER_SPRITE_VARIANTS = (2, 193, 627)

TITLE_W = 62
TITLE_H = 187
TITLE_DST_W = 37
TITLE_DST_H = 112

CRANE_W = 30
CRANE_H = 32

MENU_PALETTE_CHUNK = 0
SPLASH_PALETTE_CHUNK = 1
LOGO_PALETTE_CHUNK = 3
MESSAGE_OFFSET_CHUNK = 3
SCRIPT_CHUNK = 4
LOGO_RNG_CHUNK = 6
SCENE_CHUNK = 1
SCENE_RECORD_BYTES = 8
STORY_SCENE_NUM = 1
STORY_NUDGE_SCRIPT = 4479
STORY_SERVE_PROMPT_SCRIPT = 5002
STORY_SERVE_LEADER_SCRIPT = 4858
STORY_SERVE_ROOM_SCRIPT = 4887
STORY_SERVE_OVERHEAR_SCRIPT = 4960
STORY_POST_SHRIMP_AUNT_SCRIPT = 4981
STORY_POST_SHRIMP_LEADER_SCRIPT = 4808
STORY_POST_SHRIMP_LACKEY_SCRIPT = 4812
STORY_POST_SHRIMP_FOOD_LACKEY_SCRIPT = 4815
STORY_VIEW_X = 1152
STORY_VIEW_Y = 176
AUTOSCRIPT_REPORT_NAME = "scene1_autoscript_report.md"
STORY_VISUAL_OPS = {
    0x0013,
    0x0014,
    0x0015,
    0x0016,
    0x0046,
    0x0049,
    0x0059,
    0x0065,
    0x006C,
    0x0070,
}
AUTOSCRIPT_TRACE_FRAMES = 8
AUTOSCRIPT_DIR_NAMES = {
    0: "south",
    1: "west",
    2: "north",
    3: "east",
}
AUTOSCRIPT_OPCODE_NOTES = {
    0x0002: {
        "name": "帧级回跳 / 延时后落到下一条",
        "semantics": "当前帧结束后把 autoscript entry 改成 a；若 b != 0，则每帧递增 wScriptIdleFrameCountAuto，达到 b 后清零并改走下一条。",
        "impact": "最小调度器必须为每个对象保留独立脚本指针和 idle 计数，不能只做一次性 phase 跳转。",
    },
    0x000F: {
        "name": "设置对象朝向 / 姿态",
        "semantics": "若 a != 0xFFFF 则写入方向；若 b != 0xFFFF 则写入当前帧号；随后前进到下一条。",
        "impact": "这是适合首批接入的纯对象状态写指令，但仍依赖逐帧 entry 推进。",
    },
    0x0010: {
        "name": "直线走到指定瓦片",
        "semantics": "调用 PAL_NPCWalkTo(a, b, c, speed=3)；未到达时留在当前 entry，走到目标后才进入下一条。",
        "impact": "调度器至少要能在多帧内保留对象坐标、方向和当前 entry，不能把它收束成一次性状态切换。",
    },
}
DREAM_FRAMES = [
    (193, 0, 3),
    (193, 2, 2),
    (2, 0, 3),
    (2, 9, 2),
    (627, 0, 2),
]

SIMPLIFIED_CHAR_MAP = str.maketrans({
    "亂": "乱",
    "備": "备",
    "別": "别",
    "乾": "干",
    "幹": "干",
    "師": "师",
    "開": "开",
    "幫": "帮",
    "幾": "几",
    "應": "应",
    "後": "后",
    "會": "会",
    "來": "来",
    "個": "个",
    "們": "们",
    "爺": "爷",
    "俠": "侠",
    "侶": "侣",
    "這": "这",
    "還": "还",
    "劍": "剑",
    "動": "动",
    "厲": "厉",
    "場": "场",
    "嗎": "吗",
    "請": "请",
    "託": "托",
    "嚇": "吓",
    "啟": "启",
    "嘖": "啧",
    "夢": "梦",
    "媧": "娲",
    "嬸": "婶",
    "學": "学",
    "實": "实",
    "對": "对",
    "頭": "头",
    "將": "将",
    "專": "专",
    "幫": "帮",
    "慘": "惨",
    "慣": "惯",
    "應": "应",
    "扯": "扯",
    "撥": "拨",
    "摯": "挚",
    "數": "数",
    "敵": "敌",
    "會": "会",
    "術": "术",
    "樣": "样",
    "礙": "碍",
    "經": "经",
    "廚": "厨",
    "樓": "楼",
    "標": "标",
    "樂": "乐",
    "樁": "桩",
    "機": "机",
    "權": "权",
    "歡": "欢",
    "氣": "气",
    "沒": "没",
    "點": "点",
    "為": "为",
    "愛": "爱",
    "爛": "烂",
    "牆": "墙",
    "獨": "独",
    "現": "现",
    "從": "从",
    "當": "当",
    "瘋": "疯",
    "癢": "痒",
    "癲": "癫",
    "發": "发",
    "著": "着",
    "見": "见",
    "稱": "称",
    "記": "记",
    "窩": "窝",
    "窮": "穷",
    "紅": "红",
    "絕": "绝",
    "結": "结",
    "縱": "纵",
    "線": "线",
    "練": "练",
    "繞": "绕",
    "羅": "罗",
    "聲": "声",
    "羨": "羡",
    "義": "义",
    "聖": "圣",
    "給": "给",
    "帶": "带",
    "聞": "闻",
    "聽": "听",
    "賓": "宾",
    "臉": "脸",
    "與": "与",
    "興": "兴",
    "藝": "艺",
    "萬": "万",
    "葉": "叶",
    "號": "号",
    "產": "产",
    "處": "处",
    "圓": "圆",
    "說": "说",
    "較": "较",
    "誇": "夸",
    "話": "话",
    "該": "该",
    "誰": "谁",
    "讓": "让",
    "譯": "译",
    "讀": "读",
    "變": "变",
    "貓": "猫",
    "貴": "贵",
    "費": "费",
    "賀": "贺",
    "趕": "赶",
    "這": "这",
    "過": "过",
    "還": "还",
    "進": "进",
    "運": "运",
    "達": "达",
    "遙": "遥",
    "連": "连",
    "邊": "边",
    "鄉": "乡",
    "鄰": "邻",
    "醜": "丑",
    "針": "针",
    "錢": "钱",
    "鍋": "锅",
    "鏟": "铲",
    "關": "关",
    "際": "际",
    "隻": "只",
    "難": "难",
    "雖": "虽",
    "雙": "双",
    "靈": "灵",
    "顆": "颗",
    "願": "愿",
    "顯": "显",
    "類": "类",
    "風": "风",
    "飄": "飘",
    "飯": "饭",
    "餘": "余",
    "餓": "饿",
    "馬": "马",
    "養": "养",
    "驚": "惊",
    "體": "体",
    "領": "领",
    "髮": "发",
    "鬥": "斗",
    "鮮": "鲜",
    "蝦": "虾",
    "鳳": "凤",
    "鳴": "鸣",
    "鴛": "鸳",
    "鴦": "鸯",
    "麗": "丽",
    "麼": "么",
    "兒": "儿",
    "無": "无",
    "遊": "游",
    "閒": "闲",
    "間": "间",
    "門": "门",
    "禍": "祸",
    "裡": "里",
    "漢": "汉",
    "儉": "俭",
    "丟": "丢",
    "懶": "懒",
    "憐": "怜",
    "闆": "板",
    "棧": "栈",
    "妳": "你",
    "橫": "横",
    "許": "许",
    "賞": "赏",
    "盤": "盘",
    "財": "财",
    "計": "计",
    "銀": "银",
    "歸": "归",
    "準": "准",
    "討": "讨",
    "謝": "谢",
    "貧": "贫",
    "買": "买",
    "壺": "壶",
    "賠": "赔",
    "賴": "赖",
    "辦": "办",
    "問": "问",
    "罵": "骂",
    "廟": "庙",
    "漁": "渔",
    "煙": "烟",
    "雜": "杂",
    "藥": "药",
    "醫": "医",
    "兩": "两",
    "嘍": "喽",
    "囉": "罗",
    "懷": "怀",
    "復": "复",
})


def read_mkf_chunk(path: Path, chunk_num: int) -> bytes:
    data = path.read_bytes()
    offset0 = struct.unpack_from("<I", data, chunk_num * 4)[0]
    offset1 = struct.unpack_from("<I", data, (chunk_num + 1) * 4)[0]
    return data[offset0:offset1]


def read_rng_frame(path: Path, rng_num: int, frame_num: int) -> bytes | None:
    data = path.read_bytes()
    offset0 = struct.unpack_from("<I", data, rng_num * 4)[0]
    offset1 = struct.unpack_from("<I", data, (rng_num + 1) * 4)[0]
    if offset1 <= offset0:
        return None
    movie = data[offset0:offset1]
    frame_count = (struct.unpack_from("<I", movie, 0)[0] - 4) // 4
    if frame_num >= frame_count:
        return None
    sub0 = struct.unpack_from("<I", movie, frame_num * 4)[0]
    sub1 = struct.unpack_from("<I", movie, (frame_num + 1) * 4)[0]
    if sub1 <= sub0:
        return None
    return movie[sub0:sub1]


def yj1_get_bits(src: bytes, bitpos: list[int], count: int) -> int:
    temp = (bitpos[0] >> 4) << 1
    bptr = bitpos[0] & 0x0F
    bitpos[0] += count
    word0 = src[temp] | (src[temp + 1] << 8)
    word1 = src[temp + 2] | (src[temp + 3] << 8)
    if count > 16 - bptr:
        count = count + bptr - 16
        mask = 0xFFFF >> bptr
        return ((word0 & mask) << count) | (word1 >> (16 - count))
    return ((word0 << bptr) & 0xFFFF) >> (16 - count)


def yj1_get_loop(src: bytes, bitpos: list[int], header: bytes) -> int:
    if yj1_get_bits(src, bitpos, 1):
        return header[22]
    temp = yj1_get_bits(src, bitpos, 2)
    if temp:
        return yj1_get_bits(src, bitpos, header[18 + temp])
    return header[23]


def yj1_get_count(src: bytes, bitpos: list[int], header: bytes) -> int:
    temp = yj1_get_bits(src, bitpos, 2)
    if temp:
        if yj1_get_bits(src, bitpos, 1):
            return yj1_get_bits(src, bitpos, header[15 + temp])
        return struct.unpack_from("<H", header, temp * 2 + 4)[0]
    return struct.unpack_from("<H", header, 4)[0]


def yj1_decompress(src: bytes, max_size: int) -> bytes:
    src = src + b"\0\0\0\0"
    if src[:4] != b"YJ_1":
        raise ValueError("bad YJ1 signature")
    out_len = struct.unpack_from("<I", src, 4)[0]
    if out_len > max_size:
        raise ValueError("YJ1 output too large")

    tree_len = src[15] * 2
    flag = src[16 + tree_len:]
    bitpos = [0]
    leaf = [0] * (tree_len + 1)
    value = [0] * (tree_len + 1)
    left = [0] * (tree_len + 1)
    right = [0] * (tree_len + 1)
    left[0] = 1
    right[0] = 2
    for i in range(1, tree_len + 1):
        leaf[i] = 0 if yj1_get_bits(flag, bitpos, 1) else 1
        value[i] = src[15 + i]
        if not leaf[i]:
            left[i] = value[i] * 2 + 1
            right[i] = left[i] + 1

    src_pos = 16 + tree_len + (((tree_len >> 4) + (1 if tree_len & 0x0F else 0)) << 1)
    out = bytearray()
    block_count = struct.unpack_from("<H", src, 12)[0]
    for _ in range(block_count):
        header = src[src_pos:src_pos + 24]
        src_pos += 4
        uncomp = struct.unpack_from("<H", header, 0)[0]
        comp = struct.unpack_from("<H", header, 2)[0]
        if comp == 0:
            out.extend(src[src_pos:src_pos + uncomp])
            src_pos += uncomp
            continue
        header = src[src_pos - 4:src_pos + 20]
        src_pos += 20
        block_src = src[src_pos:]
        bitpos = [0]
        while True:
            if len(out) >= out_len:
                break
            loop = yj1_get_loop(block_src, bitpos, header)
            if loop == 0:
                break
            for _ in range(loop):
                if len(out) >= out_len:
                    break
                node = 0
                while not leaf[node]:
                    node = right[node] if yj1_get_bits(block_src, bitpos, 1) else left[node]
                out.append(value[node])

            if len(out) >= out_len:
                break
            loop = yj1_get_loop(block_src, bitpos, header)
            if loop == 0:
                break
            for _ in range(loop):
                if len(out) >= out_len:
                    break
                count = yj1_get_count(block_src, bitpos, header)
                pos_sel = yj1_get_bits(block_src, bitpos, 2)
                pos = yj1_get_bits(block_src, bitpos, header[12 + pos_sel])
                for _ in range(count):
                    if len(out) >= out_len:
                        break
                    out.append(out[-pos])
        src_pos += comp - 24

    return bytes(out[:out_len])


def rng_blit(surface: bytearray, rng: bytes) -> None:
    ptr = 0
    dst_ptr = 0
    while ptr < len(rng):
        data = rng[ptr]
        ptr += 1
        if data in (0x00, 0x13):
            break
        if data == 0x02:
            dst_ptr += 2
        elif data == 0x03:
            dst_ptr += (rng[ptr] + 1) * 2
            ptr += 1
        elif data == 0x04:
            wdata = rng[ptr] | (rng[ptr + 1] << 8)
            ptr += 2
            dst_ptr += (wdata + 1) * 2
        elif 0x06 <= data <= 0x0A:
            for _ in range(data - 5):
                surface[dst_ptr] = rng[ptr]
                surface[dst_ptr + 1] = rng[ptr + 1]
                ptr += 2
                dst_ptr += 2
        elif data == 0x0B:
            n = rng[ptr] + 1
            ptr += 1
            for _ in range(n):
                surface[dst_ptr] = rng[ptr]
                surface[dst_ptr + 1] = rng[ptr + 1]
                ptr += 2
                dst_ptr += 2
        elif data == 0x0C:
            n = (rng[ptr] | (rng[ptr + 1] << 8)) + 1
            ptr += 2
            for _ in range(n):
                surface[dst_ptr] = rng[ptr]
                surface[dst_ptr + 1] = rng[ptr + 1]
                ptr += 2
                dst_ptr += 2
        elif 0x0D <= data <= 0x10:
            n = data - 0x0B
            for _ in range(n):
                surface[dst_ptr] = rng[ptr]
                surface[dst_ptr + 1] = rng[ptr + 1]
                dst_ptr += 2
            ptr += 2
        elif data == 0x11:
            n = rng[ptr] + 1
            ptr += 1
            for _ in range(n):
                surface[dst_ptr] = rng[ptr]
                surface[dst_ptr + 1] = rng[ptr + 1]
                dst_ptr += 2
            ptr += 2
        elif data == 0x12:
            n = (rng[ptr] | (rng[ptr + 1] << 8)) + 1
            ptr += 2
            for _ in range(n):
                surface[dst_ptr] = rng[ptr]
                surface[dst_ptr + 1] = rng[ptr + 1]
                dst_ptr += 2
            ptr += 2
        else:
            raise ValueError(f"unknown RNG opcode 0x{data:02x}")


def build_gray_palette(chunk: bytes) -> list[int]:
    out = [0] * 256
    for i in range(256):
        r = chunk[i * 3] << 2
        g = chunk[i * 3 + 1] << 2
        b = chunk[i * 3 + 2] << 2
        gray = (r * 30 + g * 59 + b * 11) // 100
        gray >>= 4
        if gray > 15:
            gray = 15
        out[i] = 15 - gray
    return out


def scale_indexed(src: bytes, src_w: int, src_h: int, dst_w: int, dst_h: int) -> bytearray:
    out = bytearray(dst_w * dst_h)
    x_map = [x * src_w // dst_w for x in range(dst_w)]
    y_map = [y * src_h // dst_h for y in range(dst_h)]
    for y, sy in enumerate(y_map):
        src_row = sy * src_w
        dst_row = y * dst_w
        for x, sx in enumerate(x_map):
            out[dst_row + x] = src[src_row + sx]
    return out


def remap_pixels(src: bytes, palette: list[int], preserve_zero: bool) -> bytearray:
    out = bytearray(len(src))
    for i, px in enumerate(src):
        if preserve_zero and px == 0:
            out[i] = 0
            continue
        out[i] = palette[px] & 0x0F
    return out


def mark_exterior_zeros(src: bytes, width: int, height: int) -> bytearray:
    exterior = bytearray(width * height)
    queue: list[int] = []
    head = 0

    def push(x: int, y: int) -> None:
        idx = y * width + x
        if src[idx] == 0 and not exterior[idx]:
            exterior[idx] = 1
            queue.append(idx)

    for x in range(width):
        push(x, 0)
        push(x, height - 1)
    for y in range(height):
        push(0, y)
        push(width - 1, y)

    while head < len(queue):
        idx = queue[head]
        head += 1
        x = idx % width
        y = idx // width
        if x > 0:
            push(x - 1, y)
        if x + 1 < width:
            push(x + 1, y)
        if y > 0:
            push(x, y - 1)
        if y + 1 < height:
            push(x, y + 1)

    return exterior


def fill_mask_holes(mask: bytes, width: int, height: int) -> bytearray:
    out = bytearray(mask)
    exterior = mark_exterior_zeros(out, width, height)
    for i in range(width * height):
        if out[i] == 0 and not exterior[i]:
            out[i] = 1
    return out


def build_mask_sprite(mask: bytes, width: int, height: int, color: int = 15) -> bytearray:
    out = bytearray(width * height)
    for i in range(width * height):
        if mask[i]:
            out[i] = color
    return out


def scale_story_sprite_layers(bitmap: bytes, src_w: int, src_h: int,
                              dst_w: int, dst_h: int, palette: list[int]) -> tuple[bytearray, bytearray]:
    raw = bytearray(src_w * src_h)
    src_mask = bytearray(src_w * src_h)
    # 图像层仍然按颜色值 0 透明处理；遮罩层则按原始 RLE 的写入范围生成，
    # 这样像头发里那些“写出来但颜色值为 0”的像素也会被底板兜住。
    rle_blit(raw, bitmap, 0, 0, src_w, src_h, mask=src_mask)

    image = remap_pixels(scale_indexed(raw, src_w, src_h, dst_w, dst_h), palette, preserve_zero=True)
    floor_mask = fill_mask_holes(scale_indexed(src_mask, src_w, src_h, dst_w, dst_h), dst_w, dst_h)
    floor = build_mask_sprite(floor_mask, dst_w, dst_h, 15)
    return image, floor


def scale_up_map_character_size(value: int) -> int:
    value = (value * MAP_CHARACTER_SCALE_NUM + MAP_CHARACTER_SCALE_DEN - 1) // MAP_CHARACTER_SCALE_DEN
    if value < 1:
        value = 1
    return value


def scale_story_sprite_raw(bitmap: bytes, src_w: int, src_h: int,
                           dst_w: int, dst_h: int) -> tuple[bytearray, bytearray]:
    raw = bytearray(src_w * src_h)
    src_mask = bytearray(src_w * src_h)
    rle_blit(raw, bitmap, 0, 0, src_w, src_h, mask=src_mask)
    return scale_indexed(raw, src_w, src_h, dst_w, dst_h), scale_indexed(src_mask, src_w, src_h, dst_w, dst_h)


def pack_4bpp(src: bytes, width: int, height: int) -> bytearray:
    stride = (width + 1) // 2
    out = bytearray(stride * height)
    for y in range(height):
        row = y * width
        dst = y * stride
        for x in range(0, width, 2):
            c0 = src[row + x] & 0x0F
            c1 = src[row + x + 1] & 0x0F if x + 1 < width else 0
            out[dst + (x >> 1)] = (c0 << 4) | c1
    return out


def seal_internal_transparency(src: bytes, width: int, height: int) -> bytearray:
    out = bytearray(src)
    exterior = [0] * (width * height)
    queue: list[int] = []
    head = 0

    def push(x: int, y: int) -> None:
        idx = y * width + x
        if out[idx] == 0 and not exterior[idx]:
            exterior[idx] = 1
            queue.append(idx)

    for x in range(width):
        push(x, 0)
        push(x, height - 1)
    for y in range(height):
        push(0, y)
        push(width - 1, y)

    while head < len(queue):
        idx = queue[head]
        head += 1
        x = idx % width
        y = idx // width
        if x > 0:
            push(x - 1, y)
        if x + 1 < width:
            push(x + 1, y)
        if y > 0:
            push(x, y - 1)
        if y + 1 < height:
            push(x, y + 1)

    changed = True
    while changed:
        changed = False
        for y in range(height):
            for x in range(width):
                idx = y * width + x
                if out[idx] != 0 or exterior[idx]:
                    continue
                fill = 0
                if x > 0 and out[idx - 1] != 0:
                    fill = out[idx - 1]
                elif x + 1 < width and out[idx + 1] != 0:
                    fill = out[idx + 1]
                elif y > 0 and out[idx - width] != 0:
                    fill = out[idx - width]
                elif y + 1 < height and out[idx + width] != 0:
                    fill = out[idx + width]
                if fill != 0:
                    out[idx] = fill
                    changed = True

    return out


def seal_visual_transparency(src: bytes, width: int, height: int) -> bytearray:
    out = bytearray(src)
    changed = True

    while changed:
        changed = False
        for y in range(1, height - 1):
            row = y * width
            for x in range(1, width - 1):
                idx = row + x
                if out[idx] != 0:
                    continue

                left = any(out[row + xx] != 0 for xx in range(0, x))
                right = any(out[row + xx] != 0 for xx in range(x + 1, width))
                up = any(out[yy * width + x] != 0 for yy in range(0, y))
                down = any(out[yy * width + x] != 0 for yy in range(y + 1, height))
                if not (left and right and up and down):
                    continue

                fill = 0
                if out[idx - 1] != 0:
                    fill = out[idx - 1]
                elif out[idx + 1] != 0:
                    fill = out[idx + 1]
                elif out[idx - width] != 0:
                    fill = out[idx - width]
                elif out[idx + width] != 0:
                    fill = out[idx + width]
                else:
                    for xx in range(x - 1, -1, -1):
                        if out[row + xx] != 0:
                            fill = out[row + xx]
                            break
                    if fill == 0:
                        for xx in range(x + 1, width):
                            if out[row + xx] != 0:
                                fill = out[row + xx]
                                break
                    if fill == 0:
                        for yy in range(y - 1, -1, -1):
                            if out[yy * width + x] != 0:
                                fill = out[yy * width + x]
                                break
                    if fill == 0:
                        for yy in range(y + 1, height):
                            if out[yy * width + x] != 0:
                                fill = out[yy * width + x]
                                break

                if fill != 0:
                    out[idx] = fill
                    changed = True

    return out


def pack_2bpp(src: bytes, width: int, height: int) -> bytearray:
    stride = (width + 3) // 4
    out = bytearray(stride * height)
    for y in range(height):
        row = y * width
        dst = y * stride
        for x in range(0, width, 4):
            byte = 0
            for i in range(4):
                if x + i >= width:
                    break
                color = src[row + x + i] & 0x0F
                level = min(3, (color + 2) // 5)
                byte |= level << (6 - i * 2)
            out[dst + (x >> 2)] = byte
    return out


def read_scene_entry(scene_num: int) -> tuple[int, int, int, int]:
    scene_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCENE_CHUNK)
    base = (scene_num - 1) * SCENE_RECORD_BYTES
    return struct.unpack_from("<4H", scene_chunk, base)


def scene_map_num(scene_num: int) -> int:
    return read_scene_entry(scene_num)[0]


def scene_event_range(scene_num: int) -> tuple[int, int]:
    start = read_scene_entry(scene_num)[3]
    end = read_scene_entry(scene_num + 1)[3]
    return start, end


def normalize_story_text(text: str) -> str:
    text = text.rstrip("\0\r\n")
    text = text.replace("\u3000", "")
    return text.translate(SIMPLIFIED_CHAR_MAP)


def load_story_messages() -> list[str]:
    offset_chunk = read_mkf_chunk(ROOT / "SSS.MKF", MESSAGE_OFFSET_CHUNK)
    offsets = struct.unpack("<%dI" % (len(offset_chunk) // 4), offset_chunk)
    raw = (ROOT / "M.MSG").read_bytes()
    messages: list[str] = []
    for i in range(len(offsets) - 1):
        blob = raw[offsets[i]:offsets[i + 1]]
        messages.append(normalize_story_text(blob.decode("cp950")))
    return messages


def signed16(value: int) -> int:
    return value - 0x10000 if value & 0x8000 else value


def sprite_frame_count(sprite: bytes) -> int:
    if len(sprite) < 2:
        return 0
    return sprite[0] | (sprite[1] << 8)


def sprite_frame_size(bitmap: bytes | None) -> tuple[int, int]:
    if not bitmap:
        return 0, 0
    if bitmap[:4] == b"\x02\x00\x00\x00":
        bitmap = bitmap[4:]
    if len(bitmap) < 4:
        return 0, 0
    return bitmap[0] | (bitmap[1] << 8), bitmap[2] | (bitmap[3] << 8)


def load_mgo_sprite(sprite_num: int, cache: dict[int, bytes]) -> bytes | None:
    if sprite_num <= 0:
        return None
    if sprite_num not in cache:
        cache[sprite_num] = yj1_decompress(read_mkf_chunk(ROOT / "MGO.MKF", sprite_num), 65000)
    return cache[sprite_num]


def read_event_objects(sprite_cache: dict[int, bytes]) -> list[dict]:
    chunk = read_mkf_chunk(ROOT / "SSS.MKF", 0)
    fmt = struct.Struct("<hHHhHHhHHHHHHHHH")
    out: list[dict] = []
    for offset in range(0, len(chunk), fmt.size):
        vals = fmt.unpack_from(chunk, offset)
        obj = {
            "sVanishTime": vals[0],
            "x": vals[1],
            "y": vals[2],
            "sLayer": vals[3],
            "wTriggerScript": vals[4],
            "wAutoScript": vals[5],
            "sState": vals[6],
            "wTriggerMode": vals[7],
            "wSpriteNum": vals[8],
            "nSpriteFrames": vals[9],
            "wDirection": vals[10],
            "wCurrentFrameNum": vals[11],
            "nScriptIdleFrame": vals[12],
            "wSpritePtrOffset": vals[13],
            "nSpriteFramesAuto": vals[14],
            "wScriptIdleFrameCountAuto": vals[15],
        }
        if obj["wSpriteNum"] != 0:
            sprite = load_mgo_sprite(obj["wSpriteNum"], sprite_cache)
            if sprite is not None:
                obj["nSpriteFramesAuto"] = sprite_frame_count(sprite)
        out.append(obj)
    return out


def clone_event_objects(event_objects: list[dict]) -> list[dict]:
    return [dict(obj) for obj in event_objects]


def create_story_initial_state(sprite_cache: dict[int, bytes]) -> dict:
    scene_event_start, scene_event_end = scene_event_range(STORY_SCENE_NUM)
    return {
        "scene_num": STORY_SCENE_NUM,
        "current_object_id": 0,
        "view_x": 0,
        "view_y": 0,
        "party_direction": 0,
        "party_frame": 0,
        "player_sprite_num": 0,
        "scene_event_start": scene_event_start,
        "scene_event_end": scene_event_end,
        "event_objects": read_event_objects(sprite_cache),
    }


def create_scene_hub_state(scene_num: int, view_x: int, view_y: int,
                           sprite_cache: dict[int, bytes]) -> dict:
    state = create_story_initial_state(sprite_cache)
    state["scene_num"] = scene_num
    state["view_x"] = view_x
    state["view_y"] = view_y
    state["scene_event_start"], state["scene_event_end"] = scene_event_range(scene_num)
    return state


def clone_story_state(state: dict) -> dict:
    out = dict(state)
    out["event_objects"] = clone_event_objects(state["event_objects"])
    return out


def npc_frame_index(obj: dict) -> int:
    frame = obj["wCurrentFrameNum"]
    if obj["nSpriteFrames"] == 3:
        if frame == 2:
            frame = 0
        elif frame == 3:
            frame = 2
    if obj["nSpriteFrames"] > 0:
        return obj["wDirection"] * obj["nSpriteFrames"] + frame
    return frame


def apply_npc_walk_step(obj: dict) -> None:
    if obj["nSpriteFrames"] > 0:
        mod = 4 if obj["nSpriteFrames"] == 3 else obj["nSpriteFrames"]
        obj["wCurrentFrameNum"] = (obj["wCurrentFrameNum"] + 1) % mod
    elif obj["nSpriteFramesAuto"] > 0:
        obj["wCurrentFrameNum"] = (obj["wCurrentFrameNum"] + 1) % obj["nSpriteFramesAuto"]


def render_story_state_surface(state: dict, sprite_cache: dict[int, bytes], view_x: int, view_y: int,
                               surf_w: int, surf_h: int, include_player: bool = True,
                               exclude_object_ids: tuple[int, ...] = ()) -> bytearray:
    _, surface = render_scene_surface_size(state["scene_num"], view_x, view_y, surf_w, surf_h)
    draw_list: list[tuple[int, bytearray, bytearray, int, int, int, int]] = []

    if include_player and state["player_sprite_num"] > 0:
        sprite = load_mgo_sprite(state["player_sprite_num"], sprite_cache)
        frame = sprite_get_frame(sprite, state["party_frame"]) if sprite is not None else None
        width, height = sprite_frame_size(frame)
        if width > 0 and height > 0:
            draw_w = scale_up_map_character_size(width)
            draw_h = scale_up_map_character_size(height)
            mapped, draw_mask = scale_story_sprite_raw(frame, width, height, draw_w, draw_h)
            draw_list.append((view_y + 122, mapped, draw_mask, draw_w, draw_h,
                              160 + view_x - draw_w // 2, 122 + view_y - draw_h))

    for obj_idx in range(state["scene_event_start"], state["scene_event_end"]):
        if obj_idx + 1 in exclude_object_ids:
            continue
        obj = state["event_objects"][obj_idx]
        if obj["sState"] <= 0 or obj["sVanishTime"] > 0 or obj["wSpriteNum"] == 0:
            continue
        sprite = load_mgo_sprite(obj["wSpriteNum"], sprite_cache)
        frame = sprite_get_frame(sprite, npc_frame_index(obj)) if sprite is not None else None
        width, height = sprite_frame_size(frame)
        if width <= 0 or height <= 0:
            continue
        bottom = obj["y"] - view_y + obj["sLayer"] * 8 + 9
        draw_w = scale_up_map_character_size(width)
        draw_h = scale_up_map_character_size(height)
        mapped, draw_mask = scale_story_sprite_raw(frame, width, height, draw_w, draw_h)
        dx = obj["x"] - view_x - draw_w // 2
        dy = bottom - draw_h - obj["sLayer"] * 8 + 2
        draw_list.append((bottom, mapped, draw_mask, draw_w, draw_h, dx, dy))

    draw_list.sort(key=lambda item: item[0])
    for _, image, draw_mask, draw_w, draw_h, dx, dy in draw_list:
        blit_masked_indexed_canvas(surface, surf_w, surf_h, image, draw_mask, draw_w, draw_h, dx, dy)

    return surface


def render_story_state_p2(state: dict, palette: list[int], sprite_cache: dict[int, bytes], include_player: bool = True) -> bytearray:
    surface = render_story_state_surface(state, sprite_cache, state["view_x"], state["view_y"], FBP_W, FBP_H, include_player)

    scaled = scale_indexed(surface, FBP_W, FBP_H, SCREEN_W, SCREEN_H)
    mapped = remap_pixels(scaled, palette, preserve_zero=False)
    return pack_2bpp(mapped, SCREEN_W, SCREEN_H)


def snapshot_story_frame(state: dict, palette: list[int], sprite_cache: dict[int, bytes],
                         frames: list[bytearray], include_player: bool = True) -> int:
    packed = render_story_state_p2(state, palette, sprite_cache, include_player)
    if frames and frames[-1] == packed:
        return len(frames) - 1
    frames.append(packed)
    return len(frames) - 1


def snapshot_story_staged_frame(state: dict, palette: list[int], sprite_cache: dict[int, bytes],
                                frames: list[bytearray], center_x: int, center_y: int,
                                object_updates: dict[int, dict[str, int]] | None = None,
                                include_player: bool = True) -> int:
    staged = clone_story_state(state)
    staged["view_x"] = center_x - 160
    staged["view_y"] = center_y - 112

    if object_updates is not None:
        for object_id, updates in object_updates.items():
            obj = staged["event_objects"][object_id - 1]
            for key, value in updates.items():
                obj[key] = value

    return snapshot_story_frame(staged, palette, sprite_cache, frames, include_player)


def compact_story_frames(frames: list[bytearray], page_groups: list[list[dict]],
                         frame_values: dict[str, int]) -> tuple[list[bytearray], dict[str, int]]:
    used = set(frame_values.values())
    for pages in page_groups:
        for page in pages:
            used.add(page["frame_idx"])

    remap: dict[int, int] = {}
    compacted: list[bytearray] = []
    for old_idx, packed in enumerate(frames):
        if old_idx not in used:
            continue
        remap[old_idx] = len(compacted)
        compacted.append(packed)

    for pages in page_groups:
        for page in pages:
            page["frame_idx"] = remap[page["frame_idx"]]

    for key, old_idx in list(frame_values.items()):
        frame_values[key] = remap[old_idx]

    return compacted, frame_values


def load_map_tiles(map_num: int) -> list[int]:
    map_chunk = read_mkf_chunk(ROOT / "MAP.MKF", map_num)
    map_bytes = yj1_decompress(map_chunk, 128 * 64 * 2 * 4)
    return list(struct.unpack('<' + 'I' * (len(map_bytes) // 4), map_bytes))


def tile_is_blocked(tiles: list[int], x: int, y: int, h: int) -> bool:
    if x < 0 or x >= 64 or y < 0 or y >= 128 or h > 1:
        return True
    return ((tiles[(y * 64 + x) * 2 + h] & 0x2000) >> 13) != 0


def world_to_tile_cell(world_x: int, world_y: int) -> tuple[int, int, int]:
    tile_x = world_x // 32
    tile_y = world_y // 16
    half = 0
    xr = world_x % 32
    yr = world_y % 16

    if xr + yr * 2 >= 16:
        if xr + yr * 2 >= 48:
            tile_x += 1
            tile_y += 1
        elif 32 - xr + yr * 2 < 16:
            tile_x += 1
        elif 32 - xr + yr * 2 < 48:
            half = 1
        else:
            tile_y += 1

    return tile_x, tile_y, half


def scene_position_blocked(state: dict, tiles: list[int], world_x: int, world_y: int, include_blockers: bool) -> bool:
    tile_x, tile_y, half = world_to_tile_cell(world_x, world_y)

    if tile_is_blocked(tiles, tile_x, tile_y, half):
        return True

    if include_blockers:
        for obj in state["event_objects"][state["scene_event_start"]:state["scene_event_end"]]:
            if obj["sState"] >= 2 and abs(obj["x"] - world_x) + abs(obj["y"] - world_y) * 2 < 16:
                return True

    return False


def pack_mask_bits(bits: bytearray) -> bytearray:
    out = bytearray((len(bits) + 7) // 8)
    for i, value in enumerate(bits):
        if value:
            out[i >> 3] |= 1 << (i & 7)
    return out


def unpack_mask_bits(bits: bytes, count: int) -> bytearray:
    out = bytearray(count)
    for i in range(count):
        out[i] = (bits[i >> 3] >> (i & 7)) & 1
    return out


def slice_scene_mask(mask: dict, min_x: int, max_x: int, min_y: int, max_y: int) -> dict:
    src_w = mask["width"]
    src_h = mask["height"]
    src_min_x = mask["min_x"]
    src_min_y = mask["min_y"]
    src_bits = unpack_mask_bits(mask["world_mask"], src_w * src_h)
    width = (max_x - min_x) // 2 + 1
    height = max_y - min_y + 1
    out_bits = bytearray(width * height)
    src_x0 = (min_x - src_min_x) // 2
    src_y0 = min_y - src_min_y

    for y in range(height):
        src_row = (src_y0 + y) * src_w
        dst_row = y * width
        for x in range(width):
            out_bits[dst_row + x] = src_bits[src_row + src_x0 + x]

    return {
        "min_x": min_x,
        "min_y": min_y,
        "width": width,
        "height": height,
        "world_mask": pack_mask_bits(out_bits),
        "overlay_mask": bytearray(),
    }


def build_room_walk_mask(state: dict) -> dict:
    return build_scene_walk_mask([state], True)


def build_scene_walk_mask(states: list[dict], include_blockers: bool,
                          limit_rect: tuple[int, int, int, int] | None = None) -> dict:
    base = states[0]
    tiles = load_map_tiles(scene_map_num(base["scene_num"]))
    vectors = [(-2, -1), (2, -1), (-2, 1), (2, 1)]
    min_view_x = states[0]["view_x"]
    max_view_x = states[0]["view_x"]
    min_view_y = states[0]["view_y"]
    max_view_y = states[0]["view_y"]
    seen: set[tuple[int, int]] = set()
    queue = deque()

    for state in states:
        if state["view_x"] < min_view_x:
            min_view_x = state["view_x"]
        if state["view_x"] > max_view_x:
            max_view_x = state["view_x"]
        if state["view_y"] < min_view_y:
            min_view_y = state["view_y"]
        if state["view_y"] > max_view_y:
            max_view_y = state["view_y"]
        start = (state["view_x"] + 160, state["view_y"] + 112)
        if start not in seen:
            seen.add(start)
            queue.append(start)

    start_x, start_y = next(iter(seen))
    min_x = max_x = start_x
    min_y = max_y = start_y
    for world_x, world_y in seen:
        if world_x < min_x:
            min_x = world_x
        if world_x > max_x:
            max_x = world_x
        if world_y < min_y:
            min_y = world_y
        if world_y > max_y:
            max_y = world_y

    while queue:
        world_x, world_y = queue.popleft()
        for dx, dy in vectors:
            next_x = world_x + dx
            next_y = world_y + dy
            if limit_rect is not None:
                if next_x < limit_rect[0] or next_x > limit_rect[1]:
                    continue
                if next_y < limit_rect[2] or next_y > limit_rect[3]:
                    continue
            else:
                if next_x < min_view_x - 256 or next_x > max_view_x + 1024:
                    continue
                if next_y < min_view_y - 256 or next_y > max_view_y + 1024:
                    continue
            if (next_x, next_y) in seen:
                continue
            if scene_position_blocked(base, tiles, next_x, next_y, include_blockers):
                continue
            seen.add((next_x, next_y))
            queue.append((next_x, next_y))
            if next_x < min_x:
                min_x = next_x
            if next_x > max_x:
                max_x = next_x
            if next_y < min_y:
                min_y = next_y
            if next_y > max_y:
                max_y = next_y

    width = (max_x - min_x) // 2 + 1
    height = max_y - min_y + 1
    world_mask = bytearray(width * height)
    overlay = bytearray(SCREEN_W * SCREEN_H)

    for world_x, world_y in seen:
        world_mask[(world_y - min_y) * width + (world_x - min_x) // 2] = 1
        sx = (world_x - base["view_x"]) * SCREEN_W // FBP_W
        sy = (world_y - base["view_y"] + 10) * SCREEN_H // FBP_H
        if 0 <= sx < SCREEN_W and 0 <= sy < SCREEN_H:
            overlay[sy * SCREEN_W + sx] = 1

    return {
        "min_x": min_x,
        "min_y": min_y,
        "width": width,
        "height": height,
        "world_mask": pack_mask_bits(world_mask),
        "overlay_mask": pack_mask_bits(overlay),
    }


def build_tile_half_mask_from_world_mask(mask: dict) -> dict:
    src_w = mask["width"]
    src_h = mask["height"]
    src_min_x = mask["min_x"]
    src_min_y = mask["min_y"]
    src_bits = unpack_mask_bits(mask["world_mask"], src_w * src_h)
    cells: set[tuple[int, int, int]] = set()
    min_tile_x = 0
    max_tile_x = 0
    min_tile_y = 0
    max_tile_y = 0
    first = True

    for y in range(src_h):
        row = y * src_w
        for x in range(src_w):
            if not src_bits[row + x]:
                continue
            tile_x, tile_y, half = world_to_tile_cell(src_min_x + x * 2, src_min_y + y)
            cells.add((tile_x, tile_y, half))
            if first:
                min_tile_x = max_tile_x = tile_x
                min_tile_y = max_tile_y = tile_y
                first = False
                continue
            if tile_x < min_tile_x:
                min_tile_x = tile_x
            if tile_x > max_tile_x:
                max_tile_x = tile_x
            if tile_y < min_tile_y:
                min_tile_y = tile_y
            if tile_y > max_tile_y:
                max_tile_y = tile_y

    width = (max_tile_x - min_tile_x + 1) * 2
    height = max_tile_y - min_tile_y + 1
    out_bits = bytearray(width * height)
    for tile_x, tile_y, half in cells:
        out_bits[(tile_y - min_tile_y) * width + (tile_x - min_tile_x) * 2 + half] = 1

    return {
        "min_x": mask["min_x"],
        "min_y": mask["min_y"],
        "world_width": mask["width"],
        "world_height": mask["height"],
        "tile_min_x": min_tile_x,
        "tile_min_y": min_tile_y,
        "width": width,
        "height": height,
        "world_mask": pack_mask_bits(out_bits),
        "overlay_mask": bytearray(),
    }


def emit_byte_array(lines: list[str], name: str, data: bytes) -> None:
    lines.append(f"char {name}[{len(data)}] = {{")
    for offset in range(0, len(data), 24):
        chunk = ', '.join(str(b) for b in data[offset:offset + 24])
        lines.append(f"    {chunk},")
    lines.append("};")
    lines.append("")


def apply_object_updates(state: dict, object_updates: dict[int, dict[str, int]]) -> dict:
    staged = clone_story_state(state)
    for object_id, updates in object_updates.items():
        obj = staged["event_objects"][object_id - 1]
        for key, value in updates.items():
            obj[key] = value
    return staged


def build_scene_pan_surface(state: dict, palette: list[int], sprite_cache: dict[int, bytes],
                            mask: dict, dst_name: str,
                            exclude_object_ids: tuple[int, ...] = ()) -> dict:
    min_view_x = mask["min_x"] - 160
    min_view_y = mask["min_y"] - 112
    max_world_x = mask["min_x"] + (mask["width"] - 1) * 2
    max_world_y = mask["min_y"] + (mask["height"] - 1)
    max_view_x = max_world_x - 160
    max_view_y = max_world_y - 112
    surf_w = max_view_x - min_view_x + FBP_W
    surf_h = max_view_y - min_view_y + FBP_H
    scaled_w = surf_w * SCREEN_W // FBP_W
    scaled_h = surf_h * SCREEN_H // FBP_H

    surface = render_story_state_surface(
        state,
        sprite_cache,
        min_view_x,
        min_view_y,
        surf_w,
        surf_h,
        include_player=False,
        exclude_object_ids=exclude_object_ids,
    )
    scaled = scale_indexed(surface, surf_w, surf_h, scaled_w, scaled_h)
    mapped = remap_pixels(scaled, palette, preserve_zero=False)
    packed = pack_2bpp(mapped, scaled_w, scaled_h)
    (ROOT / dst_name).write_bytes(packed)
    print(f"wrote {dst_name} ({scaled_w}x{scaled_h}, {len(packed)} bytes)")

    return {
        "view_x": min_view_x,
        "view_y": min_view_y,
        "max_view_x": max_view_x,
        "max_view_y": max_view_y,
        "width": scaled_w,
        "height": scaled_h,
    }


def build_room_pan_surface(state: dict, palette: list[int], sprite_cache: dict[int, bytes],
                           mask: dict, dst_name: str) -> dict:
    return build_scene_pan_surface(state, palette, sprite_cache, mask, dst_name)


def scaled_story_sprite_size(src_w: int, src_h: int) -> tuple[int, int]:
    dst_w = (src_w * SCREEN_W + FBP_W // 2) // FBP_W
    dst_h = (src_h * SCREEN_H + FBP_H // 2) // FBP_H
    dst_w = scale_up_map_character_size(dst_w)
    dst_h = scale_up_map_character_size(dst_h)
    return dst_w, dst_h


def blit_masked_indexed_canvas(dst: bytearray, dst_w: int, dst_h: int,
                               src: bytes, mask: bytes, src_w: int, src_h: int, dx: int, dy: int) -> None:
    for y in range(src_h):
        ty = dy + y
        if ty < 0 or ty >= dst_h:
            continue
        src_row = y * src_w
        dst_row = ty * dst_w
        for x in range(src_w):
            tx = dx + x
            if tx < 0 or tx >= dst_w:
                continue
            if mask[src_row + x] == 0:
                continue
            dst[dst_row + tx] = src[src_row + x]


def blit_indexed_canvas(dst: bytearray, dst_w: int, dst_h: int,
                        src: bytes, src_w: int, src_h: int, dx: int, dy: int) -> None:
    for y in range(src_h):
        ty = dy + y
        if ty < 0 or ty >= dst_h:
            continue
        src_row = y * src_w
        dst_row = ty * dst_w
        for x in range(src_w):
            tx = dx + x
            if tx < 0 or tx >= dst_w:
                continue
            dst[dst_row + tx] = src[src_row + x]


def snapshot_story_script_checkpoints(script_entry: int, palette: list[int], initial_state: dict,
                                      sprite_cache: dict[int, bytes], frames: list[bytearray],
                                      checkpoints: list[int], invoking_object_id: int = 0) -> dict[int, int]:
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    state = clone_story_state(initial_state)
    state["current_object_id"] = invoking_object_id
    remaining = set(checkpoints)
    out: dict[int, int] = {}

    while remaining:
        op, a, b, c = struct.unpack_from("<4H", script_chunk, script_entry * 8)
        if op not in (0x003B, 0x003C, 0x003D, 0x003E, 0xFFFF, 0x0005, 0x008E, 0x0000, 0x0001):
            apply_story_visual_op(state, op, a, b, c)
        if script_entry in remaining:
            out[script_entry] = snapshot_story_frame(state, palette, sprite_cache, frames)
            remaining.remove(script_entry)
        if op in (0x0000, 0x0001):
            break
        script_entry += 1

    return out


def center_from_view(view_x: int, view_y: int) -> tuple[int, int]:
    return view_x + 160, view_y + 112


def advance_story_state_until(script_entry: int, stop_entry: int, initial_state: dict,
                              invoking_object_id: int = 0) -> dict:
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    state = clone_story_state(initial_state)
    state["current_object_id"] = invoking_object_id

    while script_entry <= stop_entry:
        op, a, b, c = struct.unpack_from("<4H", script_chunk, script_entry * 8)
        if op not in (0x003B, 0x003C, 0x003D, 0x003E, 0xFFFF, 0x0005, 0x008E, 0x0000, 0x0001):
            apply_story_visual_op(state, op, a, b, c)
        if op in (0x0000, 0x0001):
            break
        script_entry += 1

    return state


def apply_story_visual_op(state: dict, op: int, a: int, b: int, c: int) -> bool:
    event_objects = state["event_objects"]
    current_object_id = state["current_object_id"]
    target_id = a
    if target_id in (0, 0xFFFF):
        target_id = current_object_id

    changed = False

    if op == 0x0015 and c == 0:
        state["party_direction"] = a
        state["party_frame"] = a * 3 + b
        changed = True
    elif op == 0x0014 and current_object_id > 0:
        obj = event_objects[current_object_id - 1]
        obj["wCurrentFrameNum"] = a
        obj["wDirection"] = 0
        changed = True
    elif op == 0x0016 and target_id > 0:
        obj = event_objects[target_id - 1]
        obj["wDirection"] = b
        obj["wCurrentFrameNum"] = c
        changed = True
    elif op == 0x0046:
        state["view_x"] = a * 32 + c * 16 - 160
        state["view_y"] = b * 16 + c * 8 - 112
        changed = True
    elif op == 0x0013 and target_id > 0:
        obj = event_objects[target_id - 1]
        obj["x"] = b
        obj["y"] = c
        changed = True
    elif op == 0x0049 and target_id > 0:
        event_objects[target_id - 1]["sState"] = signed16(b)
        changed = True
    elif op == 0x0065 and a == 0:
        state["player_sprite_num"] = b
        changed = True
    elif op == 0x0059 and a > 0:
        state["scene_num"] = a
        state["scene_event_start"], state["scene_event_end"] = scene_event_range(a)
        changed = True
    elif op == 0x006C and a > 0:
        obj = event_objects[a - 1]
        obj["x"] += signed16(b)
        obj["y"] += signed16(c)
        apply_npc_walk_step(obj)
        changed = True
    elif op == 0x0070:
        target_x = a * 32 + c * 16
        target_y = b * 16 + c * 8
        x_offset = target_x - state["view_x"] - 160
        y_offset = target_y - state["view_y"] - 112
        if y_offset < 0:
            state["party_direction"] = 1 if x_offset < 0 else 2
        else:
            state["party_direction"] = 0 if x_offset < 0 else 3
        state["party_frame"] = state["party_direction"] * 3
        state["view_x"] = target_x - 160
        state["view_y"] = target_y - 112

        changed = True

    return changed


def flush_story_page(pages: list[dict], page: dict | None) -> None:
    if page is None:
        return
    if page["face"] == 0:
        page["face"] = inferred_face_for_speaker(page["speaker"])
    if page["speaker"] or page["lines"]:
        pages.append(page)


def inferred_face_for_speaker(speaker: str | None) -> int:
    if speaker == "李大娘：":
        return 55
    if speaker == "苗人头领：":
        return 59
    if speaker == "苗人喽罗：":
        return 60
    if speaker == "醉道士：":
        return 37
    return 0


def build_story_sequence_assets(script_entry: int, palette: list[int], initial_state: dict,
                                sprite_cache: dict[int, bytes], frames: list[bytearray],
                                invoking_object_id: int = 0,
                                follow_next_on_stop: int = 0,
                                flush_on_visual_change: int = 0) -> tuple[list[dict], int, dict]:
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    messages = load_story_messages()
    state = clone_story_state(initial_state)
    state["current_object_id"] = invoking_object_id
    pages: list[dict] = []
    page: dict | None = None
    top = 1
    face = 0

    while True:
        op, a, b, c = struct.unpack_from("<4H", script_chunk, script_entry * 8)

        if op == 0x003B:
            flush_story_page(pages, page)
            page = None
            top = 2
            face = 0
        elif op == 0x003C:
            flush_story_page(pages, page)
            page = None
            top = 1
            face = a
        elif op == 0x003D:
            flush_story_page(pages, page)
            page = None
            top = 0
            face = a
        elif op == 0x003E:
            flush_story_page(pages, page)
            page = None
            top = 2
            face = 0
        elif op == 0xFFFF:
            text = messages[a]
            if page is None:
                page = {
                    "top": top,
                    "face": face,
                    "speaker": None,
                    "lines": [],
                    "frame_idx": snapshot_story_frame(state, palette, sprite_cache, frames),
                    "state": clone_story_state(state),
                }
            if page["speaker"] is None and not page["lines"] and text.endswith("："):
                page["speaker"] = text
            else:
                if len(page["lines"]) >= 4:
                    flush_story_page(pages, page)
                    page = {
                        "top": top,
                        "face": face,
                        "speaker": None,
                        "lines": [],
                        "frame_idx": snapshot_story_frame(state, palette, sprite_cache, frames),
                        "state": clone_story_state(state),
                    }
                page["lines"].append(text)
        elif op in (0x0005, 0x008E):
            flush_story_page(pages, page)
            page = None
        elif op == 0x0001:
            flush_story_page(pages, page)
            if follow_next_on_stop:
                page = None
                script_entry += 1
                continue
            break
        elif op == 0x0000:
            flush_story_page(pages, page)
            break
        else:
            visual_changed = apply_story_visual_op(state, op, a, b, c)
            if flush_on_visual_change and visual_changed and page is not None and (page["speaker"] or page["lines"]):
                flush_story_page(pages, page)
                page = None

        script_entry += 1

    return pages, snapshot_story_frame(state, palette, sprite_cache, frames), state


def extract_original_enter_prelude(script_entry: int) -> list[tuple[int, int, int, int]]:
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    out: list[tuple[int, int, int, int]] = []

    while True:
        op, a, b, c = struct.unpack_from("<4H", script_chunk, script_entry * 8)
        if op in (0x003B, 0x003C, 0x003D, 0x003E, 0xFFFF, 0x0000, 0x0001):
            break
        out.append((op, a, b, c))
        script_entry += 1

    return out


def extract_first_original_dialog_chunk(script_entry: int) -> list[tuple[int, int, int, int]]:
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    out: list[tuple[int, int, int, int]] = []
    in_dialog = False

    while True:
        op, a, b, c = struct.unpack_from("<4H", script_chunk, script_entry * 8)
        if not in_dialog:
            if op in (0x003B, 0x003C, 0x003D, 0x003E):
                in_dialog = True
                out.append((op, a, b, c))
            script_entry += 1
            continue

        out.append((op, a, b, c))
        if op in (0x0005, 0x0000, 0x0001):
            break
        script_entry += 1

    return out


def extract_original_sequence_until(script_entry: int, stop_entry: int) -> list[tuple[int, int, int, int]]:
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    out: list[tuple[int, int, int, int]] = []

    while script_entry <= stop_entry:
        op, a, b, c = struct.unpack_from("<4H", script_chunk, script_entry * 8)
        out.append((op, a, b, c))
        script_entry += 1

    return out


def apply_intro_page_pose_overrides(pages: list[dict]) -> None:
    if len(pages) < 21:
        return

    # 把“是啊．．还不快过来帮忙！”提前到“一大早就有客人上门啦？”之前，
    # 让李大娘在离房半路回话，然后继续走出房门。
    pages[16], pages[17] = pages[17], pages[16]

    sleep_state = clone_story_state(pages[0]["state"])
    hit_state = clone_story_state(pages[0]["state"])
    stand_state = clone_story_state(pages[6]["state"])
    boast_state = clone_story_state(pages[10]["state"])
    leave_base_state = clone_story_state(pages[15]["state"])
    after_leave_state = clone_story_state(pages[18]["state"])

    def set_player_stand(st: dict) -> None:
        st["player_sprite_num"] = 2
        st["party_direction"] = 3
        st["party_frame"] = 9

    set_player_stand(stand_state)
    set_player_stand(leave_base_state)
    set_player_stand(after_leave_state)

    leave_step0 = clone_story_state(leave_base_state)
    leave_step1 = clone_story_state(leave_base_state)
    leave_step2 = clone_story_state(leave_base_state)
    leave_done = clone_story_state(after_leave_state)

    def pin_trapdoor(st: dict) -> None:
        st["event_objects"][8]["x"] = 1376
        st["event_objects"][8]["y"] = 288

    leave_step0["event_objects"][10]["x"] = 1292
    leave_step0["event_objects"][10]["y"] = 306
    leave_step0["event_objects"][10]["wDirection"] = 2
    leave_step0["event_objects"][10]["wCurrentFrameNum"] = 0

    leave_step1["event_objects"][10]["x"] = 1304
    leave_step1["event_objects"][10]["y"] = 302
    leave_step1["event_objects"][10]["wDirection"] = 2
    leave_step1["event_objects"][10]["wCurrentFrameNum"] = 1

    leave_step2["event_objects"][10]["x"] = 1316
    leave_step2["event_objects"][10]["y"] = 299
    leave_step2["event_objects"][10]["wDirection"] = 2
    leave_step2["event_objects"][10]["wCurrentFrameNum"] = 3

    leave_done["event_objects"][10]["sState"] = 0

    sleep_state["event_objects"][11]["wCurrentFrameNum"] = 1
    sleep_state["event_objects"][11]["wDirection"] = 2
    sleep_state["event_objects"][11]["sState"] = 2

    hit_state["event_objects"][11]["wCurrentFrameNum"] = 2
    hit_state["event_objects"][11]["wDirection"] = 2
    hit_state["event_objects"][11]["sState"] = 2

    stand_state["event_objects"][11]["wCurrentFrameNum"] = 3
    stand_state["event_objects"][11]["wDirection"] = 2
    stand_state["event_objects"][11]["sState"] = 2

    boast_state["event_objects"][11]["wCurrentFrameNum"] = 0
    boast_state["event_objects"][11]["wDirection"] = 2
    boast_state["event_objects"][11]["sState"] = 2

    leave_step0["event_objects"][10]["wCurrentFrameNum"] = 0
    leave_step1["event_objects"][10]["wCurrentFrameNum"] = 1
    leave_step2["event_objects"][10]["wCurrentFrameNum"] = 3

    for st in (sleep_state, hit_state, stand_state, boast_state, leave_step0, leave_step1, leave_step2, leave_done):
        pin_trapdoor(st)

    for idx in (0, 1):
        pages[idx]["state"] = clone_story_state(sleep_state)
    pages[2]["state"] = clone_story_state(hit_state)
    for idx in range(3, 10):
        pages[idx]["state"] = clone_story_state(stand_state)
    for idx in range(10, 13):
        pages[idx]["state"] = clone_story_state(boast_state)
    for idx in (13, 14):
        pages[idx]["state"] = clone_story_state(stand_state)
    pages[15]["state"] = clone_story_state(leave_step0)
    pages[16]["state"] = clone_story_state(leave_step1)
    pages[17]["state"] = clone_story_state(leave_done)
    for idx in range(18, len(pages)):
        pages[idx]["state"] = clone_story_state(leave_done)


def apply_hall_page_pose_overrides(hall_pages: list[dict], task_pages: list[dict]) -> None:
    intropages = len(hall_pages)
    if intropages < 12 or len(task_pages) < 2:
        return

    aunt_only_state = clone_story_state(hall_pages[0]["state"])
    miao_group_state = clone_story_state(hall_pages[3]["state"])
    task_state = clone_story_state(task_pages[0]["state"])

    aunt_only_state["view_x"] = 1108
    aunt_only_state["view_y"] = 1254
    miao_group_state["view_x"] = 1108
    miao_group_state["view_y"] = 1254
    task_state["view_x"] = 944
    task_state["view_y"] = 1514

    aunt_only_state["event_objects"][63 - 1]["sState"] = 0

    miao_group_state["event_objects"][57 - 1]["sState"] = 0
    miao_group_state["event_objects"][63 - 1]["sState"] = 0

    for oid in (60, 61, 62):
        task_state["event_objects"][oid - 1]["sState"] = 0
    task_state["event_objects"][57 - 1]["sState"] = 2
    task_state["event_objects"][57 - 1]["x"] = 1104
    task_state["event_objects"][57 - 1]["y"] = 1626
    task_state["event_objects"][57 - 1]["wDirection"] = 2
    task_state["event_objects"][57 - 1]["wCurrentFrameNum"] = 0
    task_state["event_objects"][63 - 1]["sState"] = 2
    task_state["event_objects"][63 - 1]["x"] = 1024
    task_state["event_objects"][63 - 1]["y"] = 1682
    task_state["event_objects"][63 - 1]["wDirection"] = 0
    task_state["event_objects"][63 - 1]["wCurrentFrameNum"] = 0

    for idx in range(0, 3):
        hall_pages[idx]["state"] = clone_story_state(aunt_only_state)
    for idx in range(3, len(hall_pages)):
        hall_pages[idx]["state"] = clone_story_state(miao_group_state)
    for idx in range(len(task_pages)):
        task_pages[idx]["state"] = clone_story_state(task_state)


def apply_nudge_page_pose_overrides(nudge_pages: list[dict]) -> None:
    if len(nudge_pages) < 3:
        return

    for page in nudge_pages:
        state = page["state"]
        state["event_objects"][10]["sState"] = 0
        state["event_objects"][11]["sState"] = 0
        state["event_objects"][8]["x"] = 1376
        state["event_objects"][8]["y"] = 288


def build_story_transition_frame(script_entry: int, palette: list[int], initial_state: dict,
                                 sprite_cache: dict[int, bytes], frames: list[bytearray],
                                 invoking_object_id: int = 0) -> tuple[int, dict]:
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    state = clone_story_state(initial_state)
    state["current_object_id"] = invoking_object_id

    while True:
        op, a, b, c = struct.unpack_from("<4H", script_chunk, script_entry * 8)
        if op in (0x0000, 0x0001):
            break
        apply_story_visual_op(state, op, a, b, c)
        script_entry += 1

    return snapshot_story_frame(state, palette, sprite_cache, frames), state


def bake_story_overlay_pages(pages: list[dict], palette: list[int], sprite_cache: dict[int, bytes],
                             frames: list[bytearray], exclude_object_ids: tuple[int, ...],
                             dst_name: str, dst_mask_name: str) -> None:
    data = bytearray()
    mask_data = bytearray()

    for page in pages:
        state = clone_story_state(page["state"])
        bg_state = clone_story_state(page["state"])
        for object_id in exclude_object_ids:
            if object_id - 1 < 0 or object_id - 1 >= len(bg_state["event_objects"]):
                continue
            bg_state["event_objects"][object_id - 1]["sState"] = 0

        page["frame_idx"] = snapshot_story_frame(bg_state, palette, sprite_cache, frames, include_player=False)

        overlay = bytearray(FBP_W * FBP_H)
        overlay_mask = bytearray(FBP_W * FBP_H)
        draw_list: list[tuple[int, bytes, int, int]] = []

        if state["player_sprite_num"] > 0:
            sprite = load_mgo_sprite(state["player_sprite_num"], sprite_cache)
            frame = sprite_get_frame(sprite, state["party_frame"]) if sprite is not None else None
            width, height = sprite_frame_size(frame)
            if width > 0 and height > 0:
                draw_list.append((122, frame, 160 - width // 2, 122 - height))

        for object_id in exclude_object_ids:
            if object_id - 1 < state["scene_event_start"] or object_id - 1 >= state["scene_event_end"]:
                continue
            obj = state["event_objects"][object_id - 1]
            if obj["sState"] <= 0 or obj["sVanishTime"] > 0 or obj["wSpriteNum"] == 0:
                continue
            sprite = load_mgo_sprite(obj["wSpriteNum"], sprite_cache)
            frame = sprite_get_frame(sprite, npc_frame_index(obj)) if sprite is not None else None
            width, height = sprite_frame_size(frame)
            if width <= 0 or height <= 0:
                continue
            bottom = obj["y"] - state["view_y"] + obj["sLayer"] * 8 + 9
            dx = obj["x"] - state["view_x"] - width // 2
            dy = bottom - height - obj["sLayer"] * 8 + 2
            draw_list.append((bottom, frame, dx, dy))

        draw_list.sort(key=lambda item: item[0])
        for _, frame, dx, dy in draw_list:
            rle_blit(overlay, frame, dx, dy, FBP_W, FBP_H, mask=overlay_mask)

        scaled_overlay = scale_indexed(overlay, FBP_W, FBP_H, SCREEN_W, SCREEN_H)
        mapped_overlay = remap_pixels(scaled_overlay, palette, preserve_zero=True)
        scaled_mask = scale_indexed(overlay_mask, FBP_W, FBP_H, SCREEN_W, SCREEN_H)
        filled_mask = fill_mask_holes(scaled_mask, SCREEN_W, SCREEN_H)
        floor = build_mask_sprite(filled_mask, SCREEN_W, SCREEN_H, 15)

        data.extend(pack_4bpp(mapped_overlay, SCREEN_W, SCREEN_H))
        mask_data.extend(pack_4bpp(floor, SCREEN_W, SCREEN_H))

    (ROOT / dst_name).write_bytes(data)
    (ROOT / dst_mask_name).write_bytes(mask_data)
    print(f"wrote {dst_name} ({len(pages)} pages, {len(data)} bytes)")
    print(f"wrote {dst_mask_name} ({len(pages)} pages, {len(mask_data)} bytes)")


def sample_script_instructions(script_chunk: bytes, script_entry: int, max_steps: int = 16) -> dict:
    instructions: list[dict] = []
    unique_ops: set[int] = set()
    control_targets: set[int] = set()
    stop_reason = f"max_steps({max_steps})"
    current = script_entry

    for _ in range(max_steps):
        base = current * 8
        if base + 8 > len(script_chunk):
            stop_reason = f"out_of_range({current})"
            break

        op, a, b, c = struct.unpack_from("<4H", script_chunk, base)
        unique_ops.add(op)
        if op == 0x0002:
            control_targets.add(a)
        instructions.append({
            "entry": current,
            "op": op,
            "a": a,
            "b": b,
            "c": c,
        })
        if op in (0x0000, 0x0001):
            stop_reason = f"stop(0x{op:04X})"
            break
        current += 1

    return {
        "instructions": instructions,
        "unique_ops": sorted(unique_ops),
        "control_targets": sorted(control_targets),
        "stop_reason": stop_reason,
    }


def autoscript_direction_name(direction: int) -> str:
    return AUTOSCRIPT_DIR_NAMES.get(direction, f"dir{direction}")


def simulate_autoscript_walk_step(x: int, y: int, target_x: int, target_y: int, speed: int) -> tuple[int, int, int, bool]:
    x_offset = target_x - x
    y_offset = target_y - y

    if y_offset < 0:
        direction = 1 if x_offset < 0 else 2
    else:
        direction = 0 if x_offset < 0 else 3

    if abs(x_offset) < speed * 2 or abs(y_offset) < speed * 2:
        return target_x, target_y, direction, True

    step_x = (-2 if direction in (0, 1) else 2) * speed
    step_y = (-1 if direction in (1, 2) else 1) * speed
    x += step_x
    y += step_y
    arrived = (x == target_x and y == target_y)
    return x, y, direction, arrived


def trace_autoscript_entry(script_chunk: bytes, entry: int, row: dict, max_frames: int = AUTOSCRIPT_TRACE_FRAMES) -> dict:
    pc = entry
    idle_auto = row["idle_count"]
    x = row["x"]
    y = row["y"]
    direction = row["direction"]
    current_frame = row["current_frame"]
    state = row["state"]
    frames: list[dict] = []
    stop_reason = f"max_frames({max_frames})"

    for frame_idx in range(max_frames):
        base = pc * 8
        if base + 8 > len(script_chunk):
            stop_reason = f"out_of_range({pc})"
            break

        op, a, b, c = struct.unpack_from("<4H", script_chunk, base)
        next_pc = pc
        effect = "未建模 opcode"

        if op == 0x0000:
            effect = "停止；entry 保持在当前行"
            stop_reason = "stop(0x0000)"
        elif op == 0x0001:
            next_pc = pc + 1
            effect = "停止；下次从下一条继续"
            stop_reason = "stop(0x0001)"
        elif op == 0x0002:
            old_idle = idle_auto
            if b == 0:
                next_pc = a
                effect = f"无等待回跳到 {a}；idle 维持 {idle_auto}"
            else:
                idle_auto += 1
                if idle_auto < b:
                    next_pc = a
                    effect = f"idle {old_idle}->{idle_auto}，未达阈值 {b}，回跳到 {a}"
                else:
                    idle_auto = 0
                    next_pc = pc + 1
                    effect = f"idle 达到阈值 {b} 后清零，前进到 {next_pc}"
        elif op == 0x000F:
            changes: list[str] = []
            if a != 0xFFFF:
                direction = a
                changes.append(f"dir={a}({autoscript_direction_name(a)})")
            if b != 0xFFFF:
                current_frame = b
                changes.append(f"frame={b}")
            next_pc = pc + 1
            effect = ", ".join(changes) if changes else "方向和姿态都保持不变"
        elif op == 0x0010:
            target_x = a * 32 + c * 16
            target_y = b * 16 + c * 8
            prev_x = x
            prev_y = y
            x, y, direction, arrived = simulate_autoscript_walk_step(x, y, target_x, target_y, 3)
            next_pc = pc + 1 if arrived else pc
            effect = (
                f"朝 ({target_x}, {target_y}) 直走：({prev_x}, {prev_y}) -> ({x}, {y})"
                f"，dir={direction}({autoscript_direction_name(direction)})"
            )
            if arrived:
                effect += f"，到达后前进到 {next_pc}"
            else:
                effect += "，未到达，下一帧继续执行当前 entry"
        elif op == 0x0049:
            if a != 0:
                state = b
                effect = f"对象 state 设为 {state}"
            else:
                effect = "目标对象为 0，本对象 state 不变"
            next_pc = pc + 1

        frames.append({
            "frame": frame_idx,
            "entry": pc,
            "op": op,
            "effect": effect,
            "next_entry": next_pc,
            "idle": idle_auto,
            "x": x,
            "y": y,
            "direction": direction,
            "current_frame": current_frame,
            "state": state,
        })

        if op in (0x0000, 0x0001):
            break

        pc = next_pc

    return {
        "frames": frames,
        "stop_reason": stop_reason,
    }


def bake_scene_autoscript_report(scene_num: int, event_objects: list[dict]) -> None:
    start, end = scene_event_range(scene_num)
    scene_object_ids = list(range(start + 1, end + 1))
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    autoscript_rows: list[dict] = []
    entry_to_object_ids: dict[int, list[int]] = {}
    object_rows: dict[int, dict] = {}

    for object_id in scene_object_ids:
        obj = event_objects[object_id - 1]
        if obj["wAutoScript"] <= 0:
            continue
        row = {
            "object_id": object_id,
            "trigger_script": obj["wTriggerScript"],
            "auto_script": obj["wAutoScript"],
            "trigger_mode": obj["wTriggerMode"],
            "state": obj["sState"],
            "sprite_num": obj["wSpriteNum"],
            "direction": obj["wDirection"],
            "current_frame": obj["wCurrentFrameNum"],
            "idle_frame": obj["nScriptIdleFrame"],
            "idle_count": obj["wScriptIdleFrameCountAuto"],
            "x": obj["x"],
            "y": obj["y"],
        }
        autoscript_rows.append(row)
        object_rows[object_id] = row
        entry_to_object_ids.setdefault(obj["wAutoScript"], []).append(object_id)

    sampled_entries: list[dict] = []
    sampled_ops: set[int] = set()
    unsupported_ops: set[int] = set()
    for entry in sorted(entry_to_object_ids):
        sample = sample_script_instructions(script_chunk, entry)
        trace = trace_autoscript_entry(script_chunk, entry, object_rows[entry_to_object_ids[entry][0]])
        sampled_entries.append({
            "entry": entry,
            "object_ids": entry_to_object_ids[entry],
            "sample": sample,
            "trace": trace,
        })
        for op in sample["unique_ops"]:
            sampled_ops.add(op)
            if op not in STORY_VISUAL_OPS and op not in (0x0000, 0x0001):
                unsupported_ops.add(op)

    lines = [
        "# Scene 1 Autoscript Report",
        "",
        "由 `prebake_assets.py` 自动生成，用于客栈范围内是否值得试接 `autoscript` 的离线评估。",
        "",
        "## 范围概览",
        "",
        f"- scene 1 事件对象范围：`{start}-{end - 1}`（共 `32` 个对象，对象 id `1-{end}`）",
        f"- scene 1 对象总数：`{len(scene_object_ids)}`",
        f"- 带 `wAutoScript` 的对象数：`{len(autoscript_rows)}`",
        f"- 带 `wAutoScript` 的对象 id：`{', '.join(str(row['object_id']) for row in autoscript_rows) if autoscript_rows else '无'}`",
        f"- 采样到的 autoscript opcode：`{', '.join(f'0x{op:04X}' for op in sorted(sampled_ops)) if sampled_ops else '无'}`",
        f"- 当前 `apply_story_visual_op()` 已支持且与本采样重叠的 opcode：`{', '.join(f'0x{op:04X}' for op in sorted(sampled_ops & STORY_VISUAL_OPS)) if sampled_ops & STORY_VISUAL_OPS else '无'}`",
        f"- 当前采样里尚未被现有视觉提取层覆盖的非终止 opcode：`{', '.join(f'0x{op:04X}' for op in sorted(unsupported_ops)) if unsupported_ops else '无'}`",
        "",
        "## 对象覆盖清单",
        "",
        "| 对象 id | 坐标 | Trigger | Auto | TriggerMode | 初始 State | Sprite | Dir | IdleFrame | IdleCount |",
        "| ---: | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |",
    ]

    for row in autoscript_rows:
        lines.append(
            f"| `{row['object_id']}` | `({row['x']}, {row['y']})` | `{row['trigger_script']}` | `{row['auto_script']}` | `{row['trigger_mode']}` | `{row['state']}` | `{row['sprite_num']}` | `{row['direction']}` | `{row['idle_frame']}` | `{row['idle_count']}` |"
        )

    lines.extend([
        "",
        "## Opcode 采样",
        "",
        "说明：这里只做线性静态采样，不执行条件判断，也不模拟逐帧调度；`0x0002` 仅记录脚本里出现的跳转目标。",
        "",
    ])

    semantic_ops = [op for op in sorted(sampled_ops) if op in AUTOSCRIPT_OPCODE_NOTES]
    if semantic_ops:
        lines.extend([
            "## 语义对照",
            "",
            "以下语义对照基于上游 `games/sdlpal.app/script.c` 的 `PAL_RunAutoScript()` / `PAL_InterpretInstruction()` 实现，用来判断客栈范围内是否值得补最小逐帧调度骨架。",
            "",
            "| opcode | 名称 | 当前样本语义 | 对最小调度器的影响 |",
            "| ---: | --- | --- | --- |",
        ])
        for op in semantic_ops:
            note = AUTOSCRIPT_OPCODE_NOTES[op]
            lines.append(
                f"| `0x{op:04X}` | {note['name']} | {note['semantics']} | {note['impact']} |"
            )
        lines.append("")

    for entry_info in sampled_entries:
        sample = entry_info["sample"]
        trace = entry_info["trace"]
        lines.extend([
            f"### autoscript `{entry_info['entry']}`",
            "",
            f"- 关联对象：`{', '.join(str(object_id) for object_id in entry_info['object_ids'])}`",
            f"- 线性采样终止原因：`{sample['stop_reason']}`",
            f"- 唯一 opcode：`{', '.join(f'0x{op:04X}' for op in sample['unique_ops'])}`",
            f"- 采样到的 `0x0002` 目标：`{', '.join(str(target) for target in sample['control_targets']) if sample['control_targets'] else '无'}`",
            "",
            "| entry | opcode | a | b | c |",
            "| ---: | ---: | ---: | ---: | ---: |",
        ])
        for ins in sample["instructions"]:
            lines.append(
                f"| `{ins['entry']}` | `0x{ins['op']:04X}` | `{ins['a']}` | `{ins['b']}` | `{ins['c']}` |"
            )
        lines.extend([
            "",
            f"最小 trace：按 `PAL_RunAutoScript()` 的“每帧最多执行一条指令”规则，从对象初始状态推演 `最多 {AUTOSCRIPT_TRACE_FRAMES} 帧`。",
            f"- trace 终止原因：`{trace['stop_reason']}`",
            "",
            "| frame | entry | opcode | effect | next entry | idleAuto | pos | dir | frameNum | state |",
            "| ---: | ---: | ---: | --- | ---: | ---: | --- | --- | ---: | ---: |",
        ])
        for frame in trace["frames"]:
            lines.append(
                f"| `{frame['frame']}` | `{frame['entry']}` | `0x{frame['op']:04X}` | {frame['effect']} | `{frame['next_entry']}` | `{frame['idle']}` | `({frame['x']}, {frame['y']})` | `{frame['direction']} ({autoscript_direction_name(frame['direction'])})` | `{frame['current_frame']}` | `{frame['state']}` |"
            )
        lines.append("")

    lines.extend([
        "## 结论",
        "",
        f"- scene 1 当前只有 `3 / {len(scene_object_ids)}` 个对象带 autoscript，覆盖面很小，适合作为离线语义摸底样本，但还不足以支撑直接上完整逐帧调度层。",
        "- 两个客栈苗人对象的 autoscript（`8`、`14`）都被证实是 `0x000F -> 0x0002(self)` 的两帧小循环：先把朝向/站姿钉住，再在后续每帧回跳到自身入口；这意味着最小调度器至少要保留“对象私有 pc + idle 计数 + 可重复执行的状态写”。",
        "- 对象 `11` 的 autoscript `4455` 被证实是 `0x0010` 主导的多帧移动链：它会在未到达目标瓦片前持续停留在同一 entry，直到走完后才继续执行后续 `0x0049`；因此若没有逐帧位置推进与脚本挂起/恢复边界，就无法正确承载这类 autoscript。",
        "- 基于这轮语义对照与最小 trace，结论继续收敛为：`暂不值得` 在当前客栈验收版本里直接启动 autoscript 逐帧调度骨架；若后续仍要试接，第一步应只在 `phase 5` 枢纽内补“每对象 pc / idleAuto / 位置推进”的最小执行器，而不是侵入 `phase 6-12` 的对白分页。",
        "- 结合本项目现阶段边界，这份清单更适合作为 `autoscript` 兼容性附录，而不是当前就启动运行时接线的依据。",
        "",
    ])

    (ROOT / AUTOSCRIPT_REPORT_NAME).write_text("\n".join(lines), encoding="utf-8")
    print(f"wrote {AUTOSCRIPT_REPORT_NAME} ({len(autoscript_rows)} autoscript objects)")


def collect_autoscript_objects(scene_num: int, event_objects: list[dict]) -> list[dict]:
    start, end = scene_event_range(scene_num)
    script_chunk = read_mkf_chunk(ROOT / "SSS.MKF", SCRIPT_CHUNK)
    autoscript_objects: list[dict] = []

    for obj_idx in range(start, end):
        obj = event_objects[obj_idx]
        if obj["wAutoScript"] <= 0:
            continue
        entry = obj["wAutoScript"]
        instructions: list[tuple[int, int, int, int]] = []
        pos = entry
        for _ in range(64):
            op, a, b, c = struct.unpack_from("<4H", script_chunk, pos * 8)
            instructions.append((op, a, b, c))
            pos += 1
            if op == 0x0000 or op == 0x0001:
                break
        autoscript_objects.append({
            "object_id": obj_idx + 1,
            "auto_entry": entry,
            "instructions": instructions,
        })

    return autoscript_objects


def emit_autoscript_data(scene_num: int, event_objects: list[dict]) -> None:
    lines: list[str] = ["/* Auto-generated by prebake_assets.py. Do not edit manually. */"]
    autoscript_objects = collect_autoscript_objects(scene_num, event_objects)

    lines.append(f"#define PAL_AUTOSCRIPT_OBJECT_COUNT {len(autoscript_objects)}")

    for i, row in enumerate(autoscript_objects):
        entry = row["auto_entry"]
        instrs = row["instructions"]
        count = len(instrs)
        words: list[str] = []
        for op, a, b, c in instrs:
            words.extend((str(op), str(a), str(b), str(c)))
        lines.append(f"#define PAL_AUTOSCRIPT_OBJ{i}_OBJECT_ID {row['object_id']}")
        lines.append(f"#define PAL_AUTOSCRIPT_OBJ{i}_ENTRY {entry}")
        lines.append(f"#define PAL_AUTOSCRIPT_OBJ{i}_COUNT {count}")
        lines.append(f"int g_pal_autoscript_obj{i}[PAL_AUTOSCRIPT_OBJ{i}_COUNT * 4] = {{{', '.join(words)}}};")
        lines.append("")

    if autoscript_objects:
        lines.append("int g_pal_autoscript_object_ids[PAL_AUTOSCRIPT_OBJECT_COUNT] = {")
        id_parts = [f"  PAL_AUTOSCRIPT_OBJ{i}_OBJECT_ID" for i in range(len(autoscript_objects))]
        lines.append(",\n".join(id_parts))
        lines.append("};")
        lines.append("")
        lines.append("int g_pal_autoscript_entries[PAL_AUTOSCRIPT_OBJECT_COUNT] = {")
        entry_parts = [f"  PAL_AUTOSCRIPT_OBJ{i}_ENTRY" for i in range(len(autoscript_objects))]
        lines.append(",\n".join(entry_parts))
        lines.append("};")
        lines.append("")
        lines.append("int g_pal_autoscript_counts[PAL_AUTOSCRIPT_OBJECT_COUNT] = {")
        count_parts = [f"  PAL_AUTOSCRIPT_OBJ{i}_COUNT" for i in range(len(autoscript_objects))]
        lines.append(",\n".join(count_parts))
        lines.append("};")
        lines.append("")

    (ROOT / "generated_autoscript_data.inc").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote generated_autoscript_data.inc ({len(autoscript_objects)} autoscript objects)")


ASSET_TYPE_SCENE_PAN = 1
ASSET_TYPE_WALK_MASK = 2
ASSET_TYPE_SPRITE = 3
ASSET_TYPE_FACE = 4
ASSET_TYPE_FBP = 5
ASSET_TYPE_MSG = 6
ASSET_TYPE_SCRIPT = 7

ASSET_FLAG_P2 = 0x0001
ASSET_FLAG_P4 = 0x0002
ASSET_FLAG_MASK = 0x0004
ASSET_FLAG_BIN = 0x0008


def write_asset_package(idx_name: str, dat_name: str, assets: list[dict]) -> dict:
    dat_header = struct.pack("<8sII", b"LAVXDAT1", 1, len(assets))
    idx_header = struct.pack("<8sIII", b"LAVXIDX1", 1, len(assets), 28)
    dat = bytearray(dat_header)
    idx = bytearray(idx_header)
    total_payload = 0

    for asset in assets:
        if "data" in asset:
            blob = asset["data"]
        else:
            blob = (ROOT / asset["filename"]).read_bytes()
        offset = len(dat)
        dat.extend(blob)
        total_payload += len(blob)
        idx.extend(struct.pack(
            "<7i",
            int(asset["id"]),
            int(asset["type"]),
            int(offset),
            int(len(blob)),
            int(asset.get("width", 0)),
            int(asset.get("height", 0)),
            int(asset.get("flags", 0)),
        ))

    (ROOT / dat_name).write_bytes(dat)
    (ROOT / idx_name).write_bytes(idx)
    print(f"wrote {idx_name} ({len(assets)} records)")
    print(f"wrote {dat_name} ({len(dat)} bytes)")
    return {
        "idx_name": idx_name,
        "dat_name": dat_name,
        "count": len(assets),
        "idx_bytes": len(idx),
        "dat_bytes": len(dat),
        "payload_bytes": total_payload,
        "assets": assets,
    }


def encode_dialog_page_blob(page: dict) -> bytes:
    body = list(page["lines"])
    while len(body) < 4:
        body.append("")
    payload = bytearray()
    payload.extend(struct.pack("<HH", int(page.get("top", 0)), int(page.get("face", 0))))
    for text in [page.get("speaker") or "", body[0] or "", body[1] or "", body[2] or "", body[3] or ""]:
        # TextOut/font pipeline consumes GBK bytes at runtime; PALMSG must match
        # that encoding instead of keeping host-side UTF-8 literals verbatim.
        payload.extend(text.encode("gbk"))
        payload.append(0)
    return bytes(payload)


def build_dialog_page_assets(prefix: str, base_id: int, pages: list[dict]) -> list[dict]:
    assets: list[dict] = []
    for idx, page in enumerate(pages):
        assets.append({
            "id": base_id + idx,
            "name": f"PAL_ASSET_MSG_{prefix}_{idx:02d}",
            "type": ASSET_TYPE_MSG,
            "filename": f"{prefix}_{idx:02d}.msg",
            "width": 0,
            "height": 0,
            "flags": 0,
            "data": encode_dialog_page_blob(page),
        })
    return assets


def encode_script_sequence_blob(seq: list[tuple[int, int, int, int]]) -> bytes:
    payload = bytearray()
    for op, a, b, c in seq:
        payload.extend(struct.pack("<4H", op, a, b, c))
    return bytes(payload)


def write_asset_ids_inc(asset_packages: list[dict]) -> None:
    lines = ["/* Auto-generated by prebake_assets.py. Do not edit manually. */"]
    lines.extend([
        f"#define PAL_ASSET_TYPE_SCENE_PAN {ASSET_TYPE_SCENE_PAN}",
        f"#define PAL_ASSET_TYPE_WALK_MASK {ASSET_TYPE_WALK_MASK}",
        f"#define PAL_ASSET_TYPE_SPRITE {ASSET_TYPE_SPRITE}",
        f"#define PAL_ASSET_TYPE_FACE {ASSET_TYPE_FACE}",
        f"#define PAL_ASSET_TYPE_FBP {ASSET_TYPE_FBP}",
        f"#define PAL_ASSET_TYPE_MSG {ASSET_TYPE_MSG}",
        f"#define PAL_ASSET_TYPE_SCRIPT {ASSET_TYPE_SCRIPT}",
        "",
    ])
    for package in asset_packages:
        for asset in package["assets"]:
            lines.append(f"#define {asset['name']} {asset['id']}")
    (ROOT / "pal_asset_ids.inc").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("wrote pal_asset_ids.inc")


def write_asset_report(asset_packages: list[dict]) -> None:
    lines = [
        "# LavaX Asset Report",
        "",
        "由 `prebake_assets.py` 自动生成。当前阶段同时保留散装资源与最小分类资源包。",
        "",
        "## 包概览",
        "",
        "| 包 | 记录数 | IDX 大小 | DAT 大小 | 纯载荷大小 |",
        "| --- | ---: | ---: | ---: | ---: |",
    ]
    for package in asset_packages:
        pkg_name = package["idx_name"].replace(".IDX", "")
        lines.append(
            f"| `{pkg_name}` | `{package['count']}` | `{package['idx_bytes']}` | `{package['dat_bytes']}` | `{package['payload_bytes']}` |"
        )
    lines.extend(["", "## 资源清单", ""])
    for package in asset_packages:
        pkg_name = package["idx_name"].replace(".IDX", "")
        lines.append(f"### {pkg_name}")
        lines.append("")
        lines.append("| id | name | type | 文件 | 尺寸 | flags |")
        lines.append("| ---: | --- | ---: | --- | --- | ---: |")
        for asset in package["assets"]:
            size_text = f"{asset.get('width', 0)}x{asset.get('height', 0)}"
            lines.append(
                f"| `{asset['id']}` | `{asset['name']}` | `{asset['type']}` | `{asset['filename']}` | `{size_text}` | `{asset.get('flags', 0)}` |"
            )
        lines.append("")
    (ROOT / "pal_asset_report.md").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("wrote pal_asset_report.md")


def c_string_literal(text: str | None) -> str:
    if text is None:
        return "0"
    escaped = text.replace("\\", "\\\\").replace('"', '\\"')
    return f'"{escaped}"'


def bake_story_intro_frames(frames: list[bytearray]) -> None:
    data = bytearray()
    for packed in frames:
        data.extend(packed)
    (ROOT / "story_seq.p2").write_bytes(data)
    print(f"wrote story_seq.p2 ({len(frames)} frames, {len(data)} bytes)")


def append_story_sequence(lines: list[str], function_name: str, pages: list[dict], step_var: str,
                          overlay_res_id: str | None = None, overlay_mask_res_id: str | None = None,
                          emit_draw: bool = True) -> None:
    fill_function_name = function_name.replace("draw_", "fill_").replace("_screen", "_page")

    lines.extend([
        f"void {fill_function_name}(int step, struct PalDialogState *dialog)",
        "{",
        "",
    ])

    for idx, page in enumerate(pages):
        body = list(page["lines"])
        while len(body) < 4:
            body.append(None)
        keyword = "if" if idx == 0 else "else if"
        overlay_idx = idx if overlay_res_id is not None and overlay_mask_res_id is not None else -1
        lines.extend([
            f"    {keyword} (step == {idx})",
            "    {",
            f"        dialog->frame_idx = {page['frame_idx']};",
            f"        dialog->overlay_res_id = {overlay_res_id if overlay_res_id is not None else 0};",
            f"        dialog->overlay_mask_res_id = {overlay_mask_res_id if overlay_mask_res_id is not None else 0};",
            f"        dialog->overlay_index = {overlay_idx};",
            f"        dialog->top = {page['top']};",
            f"        dialog->face_id = {page['face']};",
            f"        dialog->speaker = {c_string_literal(page['speaker'])};",
            f"        dialog->line0 = {c_string_literal(body[0])};",
            f"        dialog->line1 = {c_string_literal(body[1])};",
            f"        dialog->line2 = {c_string_literal(body[2])};",
            f"        dialog->line3 = {c_string_literal(body[3])};",
            "    }",
        ])

    if pages:
        page = pages[-1]
        body = list(page["lines"])
        while len(body) < 4:
            body.append(None)
        overlay_idx = len(pages) - 1 if overlay_res_id is not None and overlay_mask_res_id is not None else -1
        lines.extend([
            "    else",
            "    {",
            f"        dialog->frame_idx = {page['frame_idx']};",
            f"        dialog->overlay_res_id = {overlay_res_id if overlay_res_id is not None else 0};",
            f"        dialog->overlay_mask_res_id = {overlay_mask_res_id if overlay_mask_res_id is not None else 0};",
            f"        dialog->overlay_index = {overlay_idx};",
            f"        dialog->top = {page['top']};",
            f"        dialog->face_id = {page['face']};",
            f"        dialog->speaker = {c_string_literal(page['speaker'])};",
            f"        dialog->line0 = {c_string_literal(body[0])};",
            f"        dialog->line1 = {c_string_literal(body[1])};",
            f"        dialog->line2 = {c_string_literal(body[2])};",
            f"        dialog->line3 = {c_string_literal(body[3])};",
            "    }",
        ])

    lines.append("}")
    lines.append("")

    if not emit_draw:
        return

    lines.extend([
        f"void {function_name}()",
        "{",
        "",
    ])

    for idx, page in enumerate(pages):
        body = list(page["lines"])
        while len(body) < 4:
            body.append(None)
        keyword = "if" if idx == 0 else "else if"
        lines.extend([
            f"    {keyword} ({step_var} == {idx})",
            "    {",
            f"        set_story_branch_frame({page['frame_idx']});",
            "        draw_story_branch_screen();",
            *( [f"        draw_story_overlay_screen({overlay_res_id}, {overlay_mask_res_id}, {idx});"] if overlay_res_id is not None and overlay_mask_res_id is not None else [] ),
            "        draw_story_dialog_box(" 
            f"{page['top']}, {page['face']}, {c_string_literal(page['speaker'])}, {c_string_literal(body[0])}, "
            f"{c_string_literal(body[1])}, {c_string_literal(body[2])}, {c_string_literal(body[3])});",
            "    }",
        ])

    if pages:
        page = pages[-1]
        body = list(page["lines"])
        while len(body) < 4:
            body.append(None)
        lines.extend([
            "    else",
            "    {",
            f"        set_story_branch_frame({page['frame_idx']});",
            "        draw_story_branch_screen();",
            *( [f"        draw_story_overlay_screen({overlay_res_id}, {overlay_mask_res_id}, {len(pages) - 1});"] if overlay_res_id is not None and overlay_mask_res_id is not None else [] ),
            "        draw_story_dialog_box(" 
            f"{page['top']}, {page['face']}, {c_string_literal(page['speaker'])}, {c_string_literal(body[0])}, "
            f"{c_string_literal(body[1])}, {c_string_literal(body[2])}, {c_string_literal(body[3])});",
            "    }",
        ])

    lines.append("}")
    lines.append("")


def emit_story_data(intro_pages: list[dict], intro_final_frame: int,
                    nudge_pages: list[dict], nudge_final_frame: int,
                    hall_frame: int, hall_pages: list[dict], hall_final_frame: int,
                    task_pages: list[dict], task_final_frame: int,
                    serve_pages: list[dict], serve_final_frame: int,
                    drunk_pages: list[dict], drunk_final_frame: int,
                    shrimp_pages: list[dict], shrimp_final_frame: int,
                    linger_pages: list[dict], linger_final_frame: int,
                    hall_group_frame: int, hall_miao_frame: int, hall_reward_frame: int,
                    drunk_door_frame: int, drunk_gone_frame: int,
                    shrimp_aunt_frame: int, shrimp_money_frame: int, shrimp_sendoff_frame: int,
                     linger_aunt_frame: int, linger_leader_frame: int,
                     linger_lackey_frame: int, linger_food_frame: int,
                     hub_intro_final_frame: int, hub_nudge_final_frame: int,
                     hub_task_final_frame: int, hub_serve_final_frame: int,
                     hub_hall_frame: int, hub_hall_reward_frame: int,
                     hub_drunk_door_frame: int, hub_shrimp_aunt_frame: int,
                     hub_linger_leader_frame: int, hub_linger_lackey_frame: int,
                     hub_linger_food_frame: int,
                     intro_walkout_frames: list[int],
                    intro_aunt_walkout_frames: list[int],
                    room_intro_mask: dict,
                    room_nudge_mask: dict,
                    storage_room_mask: dict,
                    aunt_room_mask: dict,
                    corridor_room_left_mask: dict,
                    corridor_room_right_mask: dict,
                    room_intro_pan: dict,
                    room_nudge_pan: dict,
                    storage_room_pan: dict,
                    aunt_room_pan: dict,
                    corridor_room_left_pan: dict,
                    corridor_room_right_pan: dict,
                     hall_mask: dict,
                     hall_pan: dict,
                     outside_mask: dict,
                     outside_pan: dict,
                     hall_west_mask: dict,
                     hall_west_pan: dict,
                     scene1_initial_state: dict) -> None:
    scene1_enter_script = read_scene_entry(1)[1]
    scene2_enter_script = read_scene_entry(2)[1]
    scene3_enter_script = read_scene_entry(3)[1]
    scene4_enter_script = read_scene_entry(4)[1]
    scene1_enter_prelude = extract_original_enter_prelude(scene1_enter_script)
    scene1_enter_dialog0 = extract_first_original_dialog_chunk(scene1_enter_script)
    scene1_enter_stage0 = extract_original_sequence_until(scene1_enter_script, 8023)
    scene1_enter_stage1 = extract_original_sequence_until(scene1_enter_script, 8122)
    scene1_enter_stage2 = extract_original_sequence_until(scene1_enter_script, 8144)
    scene1_objects = scene1_initial_state["event_objects"][scene1_initial_state["scene_event_start"]:scene1_initial_state["scene_event_end"]]
    scene4_enter_prelude = extract_original_enter_prelude(scene4_enter_script) if scene4_enter_script else []
    messages = load_story_messages()
    face_ids = sorted({page["face"] for group in (intro_pages, nudge_pages, hall_pages, task_pages,
                                                   serve_pages, drunk_pages, shrimp_pages, linger_pages)
                       for page in group if page.get("face", 0) > 0})
    _hdr = "/* Auto-generated by prebake_assets.py. Do not edit manually. */"

    meta_lines = [
        _hdr,
        f"#define STORY_SCENE1_ENTER_SCRIPT {scene1_enter_script}",
        f"#define STORY_SCENE2_ENTER_SCRIPT {scene2_enter_script}",
        f"#define STORY_SCENE3_ENTER_SCRIPT {scene3_enter_script}",
        f"#define STORY_SCENE4_ENTER_SCRIPT {scene4_enter_script}",
        f"#define STORY_SCENE1_ENTER_PRELUDE_COUNT {len(scene1_enter_prelude)}",
        f"#define STORY_SCENE1_ENTER_DIALOG0_COUNT {len(scene1_enter_dialog0)}",
        f"#define STORY_SCENE1_ENTER_STAGE0_COUNT {len(scene1_enter_stage0)}",
        f"#define STORY_SCENE1_ENTER_STAGE1_COUNT {len(scene1_enter_stage1)}",
        f"#define STORY_SCENE1_ENTER_STAGE2_COUNT {len(scene1_enter_stage2)}",
        f"#define STORY_SCENE1_EVENT_COUNT {len(scene1_objects)}",
        f"#define STORY_SCENE4_ENTER_PRELUDE_COUNT {len(scene4_enter_prelude)}",
        f"#define STORY_SCENE1_DIALOG0_FRAME {intro_pages[0]['frame_idx']}",
        "#define STORY_SCENE1_DIALOG0_OVERLAY 0",
        f"#define STORY_FACE_COUNT {len(face_ids)}",
        f"#define STORY_INTRO_PAGES {len(intro_pages)}",
        f"#define STORY_INTRO_FINAL_FRAME {intro_final_frame}",
        f"#define STORY_NUDGE_PAGES {len(nudge_pages)}",
        f"#define STORY_NUDGE_FINAL_FRAME {nudge_final_frame}",
        f"#define STORY_HALL_FRAME {hall_frame}",
        f"#define STORY_HALL_PAGES {len(hall_pages)}",
        f"#define STORY_HALL_FINAL_FRAME {hall_final_frame}",
        f"#define STORY_TASK_PAGES {len(task_pages)}",
        f"#define STORY_TASK_FINAL_FRAME {task_final_frame}",
        f"#define STORY_SERVE_PAGES {len(serve_pages)}",
        f"#define STORY_SERVE_FINAL_FRAME {serve_final_frame}",
        f"#define STORY_DRUNK_PAGES {len(drunk_pages)}",
        f"#define STORY_DRUNK_FINAL_FRAME {drunk_final_frame}",
        f"#define STORY_SHRIMP_PAGES {len(shrimp_pages)}",
        f"#define STORY_SHRIMP_FINAL_FRAME {shrimp_final_frame}",
        f"#define STORY_LINGER_PAGES {len(linger_pages)}",
        f"#define STORY_LINGER_FINAL_FRAME {linger_final_frame}",
        f"#define STORY_HUB_HALL_GROUP_FRAME {hall_group_frame}",
        f"#define STORY_HUB_HALL_MIAO_FRAME {hall_miao_frame}",
        f"#define STORY_HUB_HALL_REWARD_FRAME {hall_reward_frame}",
        f"#define STORY_HUB_DRUNK_DOOR_FRAME {drunk_door_frame}",
        f"#define STORY_HUB_DRUNK_GONE_FRAME {drunk_gone_frame}",
        f"#define STORY_HUB_SHRIMP_AUNT_FRAME {shrimp_aunt_frame}",
        f"#define STORY_HUB_SHRIMP_MONEY_FRAME {shrimp_money_frame}",
        f"#define STORY_HUB_SHRIMP_SENDOFF_FRAME {shrimp_sendoff_frame}",
        f"#define STORY_HUB_LINGER_AUNT_FRAME {linger_aunt_frame}",
        f"#define STORY_HUB_LINGER_LEADER_FRAME {linger_leader_frame}",
        f"#define STORY_HUB_LINGER_LACKEY_FRAME {linger_lackey_frame}",
        f"#define STORY_HUB_LINGER_FOOD_FRAME {linger_food_frame}",
        f"#define STORY_HUB_INTRO_FINAL_FRAME {hub_intro_final_frame}",
        f"#define STORY_HUB_NUDGE_FINAL_FRAME {hub_nudge_final_frame}",
        f"#define STORY_HUB_TASK_FINAL_FRAME {hub_task_final_frame}",
        f"#define STORY_HUB_SERVE_FINAL_FRAME {hub_serve_final_frame}",
        f"#define STORY_HUB_HALL_FRAME {hub_hall_frame}",
        f"#define STORY_HUB_HALL_REWARD_CLEAN_FRAME {hub_hall_reward_frame}",
        f"#define STORY_HUB_DRUNK_DOOR_CLEAN_FRAME {hub_drunk_door_frame}",
        f"#define STORY_HUB_SHRIMP_AUNT_CLEAN_FRAME {hub_shrimp_aunt_frame}",
        f"#define STORY_HUB_LINGER_LEADER_CLEAN_FRAME {hub_linger_leader_frame}",
        f"#define STORY_HUB_LINGER_LACKEY_CLEAN_FRAME {hub_linger_lackey_frame}",
        f"#define STORY_HUB_LINGER_FOOD_CLEAN_FRAME {hub_linger_food_frame}",
    ]
    if intro_walkout_frames:
        meta_lines.append(f"#define STORY_INTRO_WALKOUT_FRAME_COUNT {len(intro_walkout_frames)}")
    if intro_aunt_walkout_frames:
        meta_lines.append(f"#define STORY_INTRO_AUNT_WALKOUT_FRAME_COUNT {len(intro_aunt_walkout_frames)}")

    script_lines = [_hdr]
    if scene1_enter_prelude:
        words: list[str] = []
        for op, a, b, c in scene1_enter_prelude:
            words.extend((str(op), str(a), str(b), str(c)))
        script_lines.append(f"int g_story_scene1_enter_prelude[STORY_SCENE1_ENTER_PRELUDE_COUNT * 4] = {{{', '.join(words)}}};")
        script_lines.append("")

    if scene1_enter_dialog0:
        words = []
        for op, a, b, c in scene1_enter_dialog0:
            words.extend((str(op), str(a), str(b), str(c)))
        script_lines.append(f"int g_story_scene1_enter_dialog0[STORY_SCENE1_ENTER_DIALOG0_COUNT * 4] = {{{', '.join(words)}}};")
        script_lines.append(f"char g_story_scene1_dialog0_speaker[] = {c_string_literal(intro_pages[0]['speaker'])};")
        body = list(intro_pages[0]['lines']) + [""] * 4
        script_lines.append(f"char g_story_scene1_dialog0_line0[] = {c_string_literal(body[0])};")
        script_lines.append(f"char g_story_scene1_dialog0_line1[] = {c_string_literal(body[1])};")
        script_lines.append(f"char g_story_scene1_dialog0_line2[] = {c_string_literal(body[2])};")
        script_lines.append(f"char g_story_scene1_dialog0_line3[] = {c_string_literal(body[3])};")
        script_lines.append("")

    if scene1_enter_stage0:
        words = []
        for op, a, b, c in scene1_enter_stage0:
            words.extend((str(op), str(a), str(b), str(c)))
        script_lines.append(f"int g_story_scene1_enter_stage0[STORY_SCENE1_ENTER_STAGE0_COUNT * 4] = {{{', '.join(words)}}};")
        script_lines.append("")

    if scene1_enter_stage1:
        words = []
        for op, a, b, c in scene1_enter_stage1:
            words.extend((str(op), str(a), str(b), str(c)))
        script_lines.append(f"int g_story_scene1_enter_stage1[STORY_SCENE1_ENTER_STAGE1_COUNT * 4] = {{{', '.join(words)}}};")
        script_lines.append("")

    if scene1_enter_stage2:
        words = []
        for op, a, b, c in scene1_enter_stage2:
            words.extend((str(op), str(a), str(b), str(c)))
        script_lines.append(f"int g_story_scene1_enter_stage2[STORY_SCENE1_ENTER_STAGE2_COUNT * 4] = {{{', '.join(words)}}};")
        script_lines.append("")

    if scene1_objects:
        script_lines.append(f"int g_story_scene1_event_state_init[STORY_SCENE1_EVENT_COUNT] = {{{', '.join(str(int(obj['sState'])) for obj in scene1_objects)}}};")
        script_lines.append(f"int g_story_scene1_event_dir_init[STORY_SCENE1_EVENT_COUNT] = {{{', '.join(str(int(obj['wDirection'])) for obj in scene1_objects)}}};")
        script_lines.append(f"int g_story_scene1_event_frame_init[STORY_SCENE1_EVENT_COUNT] = {{{', '.join(str(int(obj['wCurrentFrameNum'])) for obj in scene1_objects)}}};")
        script_lines.append(f"int g_story_scene1_event_x_init[STORY_SCENE1_EVENT_COUNT] = {{{', '.join(str(int(obj['x'])) for obj in scene1_objects)}}};")
        script_lines.append(f"int g_story_scene1_event_y_init[STORY_SCENE1_EVENT_COUNT] = {{{', '.join(str(int(obj['y'])) for obj in scene1_objects)}}};")
        script_lines.append("")

    if scene4_enter_prelude:
        words = []
        for op, a, b, c in scene4_enter_prelude:
            words.extend((str(op), str(a), str(b), str(c)))
        script_lines.append(f"int g_story_scene4_enter_prelude[STORY_SCENE4_ENTER_PRELUDE_COUNT * 4] = {{{', '.join(words)}}};")
        script_lines.append("")

    if face_ids:
        script_lines.append(f"int g_story_face_ids[STORY_FACE_COUNT] = {{{', '.join(str(face_id) for face_id in face_ids)}}};")
        script_lines.append("")

    if intro_walkout_frames:
        script_lines.append(f"int g_story_intro_walkout_frames[STORY_INTRO_WALKOUT_FRAME_COUNT] = {{{', '.join(str(frame) for frame in intro_walkout_frames)}}};")
        script_lines.append("")

    if intro_aunt_walkout_frames:
        script_lines.append(f"int g_story_intro_aunt_walkout_frames[STORY_INTRO_AUNT_WALKOUT_FRAME_COUNT] = {{{', '.join(str(frame) for frame in intro_aunt_walkout_frames)}}};")
        script_lines.append("")

    mask_lines = [
        _hdr,
        f"#define ROOM_INTRO_MASK_MIN_X {room_intro_mask['min_x']}",
        f"#define ROOM_INTRO_MASK_MIN_Y {room_intro_mask['min_y']}",
        f"#define ROOM_INTRO_MASK_W {room_intro_mask['width']}",
        f"#define ROOM_INTRO_MASK_H {room_intro_mask['height']}",
        f"#define ROOM_NUDGE_MASK_MIN_X {room_nudge_mask['min_x']}",
        f"#define ROOM_NUDGE_MASK_MIN_Y {room_nudge_mask['min_y']}",
        f"#define ROOM_NUDGE_MASK_W {room_nudge_mask['width']}",
        f"#define ROOM_NUDGE_MASK_H {room_nudge_mask['height']}",
        f"#define STORAGE_ROOM_MASK_MIN_X {storage_room_mask['min_x']}",
        f"#define STORAGE_ROOM_MASK_MIN_Y {storage_room_mask['min_y']}",
        f"#define STORAGE_ROOM_MASK_W {storage_room_mask['width']}",
        f"#define STORAGE_ROOM_MASK_H {storage_room_mask['height']}",
        f"#define AUNT_ROOM_MASK_MIN_X {aunt_room_mask['min_x']}",
        f"#define AUNT_ROOM_MASK_MIN_Y {aunt_room_mask['min_y']}",
        f"#define AUNT_ROOM_MASK_W {aunt_room_mask['width']}",
        f"#define AUNT_ROOM_MASK_H {aunt_room_mask['height']}",
        f"#define CORRIDOR_ROOM_LEFT_MASK_MIN_X {corridor_room_left_mask['min_x']}",
        f"#define CORRIDOR_ROOM_LEFT_MASK_MIN_Y {corridor_room_left_mask['min_y']}",
        f"#define CORRIDOR_ROOM_LEFT_MASK_W {corridor_room_left_mask['width']}",
        f"#define CORRIDOR_ROOM_LEFT_MASK_H {corridor_room_left_mask['height']}",
        f"#define CORRIDOR_ROOM_RIGHT_MASK_MIN_X {corridor_room_right_mask['min_x']}",
        f"#define CORRIDOR_ROOM_RIGHT_MASK_MIN_Y {corridor_room_right_mask['min_y']}",
        f"#define CORRIDOR_ROOM_RIGHT_MASK_W {corridor_room_right_mask['width']}",
        f"#define CORRIDOR_ROOM_RIGHT_MASK_H {corridor_room_right_mask['height']}",
        f"#define ROOM_INTRO_PAN_VIEW_X {room_intro_pan['view_x']}",
        f"#define ROOM_INTRO_PAN_VIEW_Y {room_intro_pan['view_y']}",
        f"#define ROOM_INTRO_PAN_MAX_VIEW_X {room_intro_pan['max_view_x']}",
        f"#define ROOM_INTRO_PAN_MAX_VIEW_Y {room_intro_pan['max_view_y']}",
        f"#define ROOM_INTRO_PAN_W {room_intro_pan['width']}",
        f"#define ROOM_INTRO_PAN_H {room_intro_pan['height']}",
        f"#define ROOM_NUDGE_PAN_VIEW_X {room_nudge_pan['view_x']}",
        f"#define ROOM_NUDGE_PAN_VIEW_Y {room_nudge_pan['view_y']}",
        f"#define ROOM_NUDGE_PAN_MAX_VIEW_X {room_nudge_pan['max_view_x']}",
        f"#define ROOM_NUDGE_PAN_MAX_VIEW_Y {room_nudge_pan['max_view_y']}",
        f"#define ROOM_NUDGE_PAN_W {room_nudge_pan['width']}",
        f"#define ROOM_NUDGE_PAN_H {room_nudge_pan['height']}",
        f"#define STORAGE_ROOM_PAN_VIEW_X {storage_room_pan['view_x']}",
        f"#define STORAGE_ROOM_PAN_VIEW_Y {storage_room_pan['view_y']}",
        f"#define STORAGE_ROOM_PAN_MAX_VIEW_X {storage_room_pan['max_view_x']}",
        f"#define STORAGE_ROOM_PAN_MAX_VIEW_Y {storage_room_pan['max_view_y']}",
        f"#define STORAGE_ROOM_PAN_W {storage_room_pan['width']}",
        f"#define STORAGE_ROOM_PAN_H {storage_room_pan['height']}",
        f"#define AUNT_ROOM_PAN_VIEW_X {aunt_room_pan['view_x']}",
        f"#define AUNT_ROOM_PAN_VIEW_Y {aunt_room_pan['view_y']}",
        f"#define AUNT_ROOM_PAN_MAX_VIEW_X {aunt_room_pan['max_view_x']}",
        f"#define AUNT_ROOM_PAN_MAX_VIEW_Y {aunt_room_pan['max_view_y']}",
        f"#define AUNT_ROOM_PAN_W {aunt_room_pan['width']}",
        f"#define AUNT_ROOM_PAN_H {aunt_room_pan['height']}",
        f"#define CORRIDOR_ROOM_LEFT_PAN_VIEW_X {corridor_room_left_pan['view_x']}",
        f"#define CORRIDOR_ROOM_LEFT_PAN_VIEW_Y {corridor_room_left_pan['view_y']}",
        f"#define CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_X {corridor_room_left_pan['max_view_x']}",
        f"#define CORRIDOR_ROOM_LEFT_PAN_MAX_VIEW_Y {corridor_room_left_pan['max_view_y']}",
        f"#define CORRIDOR_ROOM_LEFT_PAN_W {corridor_room_left_pan['width']}",
        f"#define CORRIDOR_ROOM_LEFT_PAN_H {corridor_room_left_pan['height']}",
        f"#define CORRIDOR_ROOM_RIGHT_PAN_VIEW_X {corridor_room_right_pan['view_x']}",
        f"#define CORRIDOR_ROOM_RIGHT_PAN_VIEW_Y {corridor_room_right_pan['view_y']}",
        f"#define CORRIDOR_ROOM_RIGHT_PAN_MAX_VIEW_X {corridor_room_right_pan['max_view_x']}",
        f"#define CORRIDOR_ROOM_RIGHT_PAN_MAX_VIEW_Y {corridor_room_right_pan['max_view_y']}",
        f"#define CORRIDOR_ROOM_RIGHT_PAN_W {corridor_room_right_pan['width']}",
        f"#define CORRIDOR_ROOM_RIGHT_PAN_H {corridor_room_right_pan['height']}",
        f"#define HALL_MASK_MIN_X {hall_mask['min_x']}",
        f"#define HALL_MASK_MIN_Y {hall_mask['min_y']}",
        f"#define HALL_MASK_WORLD_W {hall_mask['world_width']}",
        f"#define HALL_MASK_WORLD_H {hall_mask['world_height']}",
        f"#define HALL_TILE_MASK_MIN_X {hall_mask['tile_min_x']}",
        f"#define HALL_TILE_MASK_MIN_Y {hall_mask['tile_min_y']}",
        f"#define HALL_MASK_W {hall_mask['width']}",
        f"#define HALL_MASK_H {hall_mask['height']}",
        f"#define HALL_WEST_MASK_MIN_X {hall_west_mask['min_x']}",
        f"#define HALL_WEST_MASK_MIN_Y {hall_west_mask['min_y']}",
        f"#define HALL_WEST_MASK_W {hall_west_mask['width']}",
        f"#define HALL_WEST_MASK_H {hall_west_mask['height']}",
        f"#define HALL_PAN_VIEW_X {hall_pan['view_x']}",
        f"#define HALL_PAN_VIEW_Y {hall_pan['view_y']}",
        f"#define HALL_PAN_MAX_VIEW_X {hall_pan['max_view_x']}",
        f"#define HALL_PAN_MAX_VIEW_Y {hall_pan['max_view_y']}",
        f"#define HALL_PAN_W {hall_pan['width']}",
        f"#define HALL_PAN_H {hall_pan['height']}",
        f"#define HALL_WEST_PAN_VIEW_X {hall_west_pan['view_x']}",
        f"#define HALL_WEST_PAN_VIEW_Y {hall_west_pan['view_y']}",
        f"#define HALL_WEST_PAN_MAX_VIEW_X {hall_west_pan['max_view_x']}",
        f"#define HALL_WEST_PAN_MAX_VIEW_Y {hall_west_pan['max_view_y']}",
        f"#define HALL_WEST_PAN_W {hall_west_pan['width']}",
        f"#define HALL_WEST_PAN_H {hall_west_pan['height']}",
        f"#define OUTSIDE_MASK_MIN_X {outside_mask['min_x']}",
        f"#define OUTSIDE_MASK_MIN_Y {outside_mask['min_y']}",
        f"#define OUTSIDE_MASK_W {outside_mask['width']}",
        f"#define OUTSIDE_MASK_H {outside_mask['height']}",
        f"#define OUTSIDE_PAN_VIEW_X {outside_pan['view_x']}",
        f"#define OUTSIDE_PAN_VIEW_Y {outside_pan['view_y']}",
        f"#define OUTSIDE_PAN_MAX_VIEW_X {outside_pan['max_view_x']}",
        f"#define OUTSIDE_PAN_MAX_VIEW_Y {outside_pan['max_view_y']}",
        f"#define OUTSIDE_PAN_W {outside_pan['width']}",
        f"#define OUTSIDE_PAN_H {outside_pan['height']}",
    ]

    page_lines = [_hdr]
    append_story_sequence(page_lines, "draw_story_intro_screen", intro_pages, "current_intro_dialog_step()", "PAL_RES_INTRO_OVERLAY", "PAL_RES_INTRO_OVERLAY_MASK", False)
    append_story_sequence(page_lines, "draw_story_nudge_screen", nudge_pages, "g_nudge_step", "PAL_RES_NUDGE_OVERLAY", "PAL_RES_NUDGE_OVERLAY_MASK", False)
    append_story_sequence(page_lines, "draw_story_hall_screen", hall_pages, "g_hall_step", "PAL_RES_HALL_OVERLAY", "PAL_RES_HALL_OVERLAY_MASK", False)
    append_story_sequence(page_lines, "draw_story_task_screen", task_pages, "g_task_step", "PAL_RES_TASK_OVERLAY", "PAL_RES_TASK_OVERLAY_MASK", False)
    append_story_sequence(page_lines, "draw_story_serve_screen", serve_pages, "g_serve_step", None, None, False)
    append_story_sequence(page_lines, "draw_story_drunk_screen", drunk_pages, "g_drunk_step", None, None, False)
    append_story_sequence(page_lines, "draw_story_shrimp_screen", shrimp_pages, "g_shrimp_step", None, None, False)
    append_story_sequence(page_lines, "draw_story_linger_screen", linger_pages, "g_linger_step", None, None, False)

    (ROOT / "generated_scene_meta.inc").write_text("\n".join(meta_lines) + "\n", encoding="utf-8")
    (ROOT / "generated_original_script.inc").write_text("\n".join(script_lines) + "\n", encoding="utf-8")
    (ROOT / "generated_walk_masks.inc").write_text("\n".join(mask_lines) + "\n", encoding="utf-8")
    (ROOT / "generated_story_pages.inc").write_text("\n".join(page_lines) + "\n", encoding="utf-8")

    lines = meta_lines + [""] + script_lines + [""] + mask_lines + [""] + page_lines
    (ROOT / "story_intro_data.inc").write_text("\n".join(lines), encoding="utf-8")
    print(f"wrote generated_scene_meta.inc + generated_original_script.inc + generated_walk_masks.inc + generated_story_pages.inc ({len(intro_pages)} intro pages, {len(nudge_pages)} nudge pages, {len(hall_pages)} hall pages, {len(task_pages)} task pages, {len(serve_pages)} serve pages, {len(drunk_pages)} drunk pages, {len(shrimp_pages)} shrimp pages, {len(linger_pages)} linger pages)")


def bake_story_faces(face_ids: list[int], palette: list[int]) -> None:
    data = bytearray()
    mask_data = bytearray()
    for face_id in face_ids:
        bitmap = read_mkf_chunk(ROOT / "RGM.MKF", face_id)
        if bitmap[:4] == b"\x02\x00\x00\x00":
            bitmap = bitmap[4:]
        width = bitmap[0] | (bitmap[1] << 8)
        height = bitmap[2] | (bitmap[3] << 8)
        mapped, floor = scale_story_sprite_layers(bitmap, width, height, STORY_FACE_W, STORY_FACE_H, palette)
        data.extend(pack_4bpp(mapped, STORY_FACE_W, STORY_FACE_H))
        mask_data.extend(pack_4bpp(floor, STORY_FACE_W, STORY_FACE_H))

    (ROOT / "story_faces.p4").write_bytes(data)
    (ROOT / "story_faces_mask.p4").write_bytes(mask_data)
    print(f"wrote story_faces.p4 ({len(face_ids)} faces, {len(data)} bytes)")
    print(f"wrote story_faces_mask.p4 ({len(face_ids)} faces, {len(mask_data)} bytes)")


def bake_story_actor_frames_for_sprite(sprite_num: int, palette: list[int], sprite_cache: dict[int, bytes], dst_name: str, dst_mask_name: str) -> None:
    sprite = load_mgo_sprite(sprite_num, sprite_cache)
    if sprite is None:
        raise RuntimeError(f"missing player sprite {sprite_num}")

    data = bytearray()
    mask_data = bytearray()
    valid_frames: list[bytes] = []
    frame_total = sprite_frame_count(sprite)
    for frame_idx in range(frame_total):
        frame = sprite_get_frame(sprite, frame_idx)
        width, height = sprite_frame_size(frame)
        if width <= 0 or height <= 0:
            break
        if width > 128 or height > 128:
            break
        valid_frames.append(frame)

    if not valid_frames:
        raise RuntimeError(f"no valid player sprite frames for {sprite_num}")

    for frame_idx in range(STORY_ACTOR_FRAMES):
        frame = valid_frames[frame_idx % len(valid_frames)]
        width, height = sprite_frame_size(frame)
        mapped, floor = scale_story_sprite_layers(frame, width, height, STORY_ACTOR_W, STORY_ACTOR_H, palette)
        data.extend(pack_4bpp(mapped, STORY_ACTOR_W, STORY_ACTOR_H))
        mask_data.extend(pack_4bpp(floor, STORY_ACTOR_W, STORY_ACTOR_H))

    (ROOT / dst_name).write_bytes(data)
    (ROOT / dst_mask_name).write_bytes(mask_data)
    print(f"wrote {dst_name} ({STORY_ACTOR_FRAMES} frames, {len(data)} bytes)")
    print(f"wrote {dst_mask_name} ({STORY_ACTOR_FRAMES} frames, {len(mask_data)} bytes)")


def bake_story_actor_frames(palette: list[int], sprite_cache: dict[int, bytes]) -> None:
    bake_story_actor_frames_for_sprite(STORY_PLAYER_SPRITE_NUM, palette, sprite_cache,
                                       "story_actor.p4", "story_actor_mask.p4")
    bake_story_actor_frames_for_sprite(193, palette, sprite_cache,
                                       "story_actor_193.p4", "story_actor_193_mask.p4")
    bake_story_actor_frames_for_sprite(627, palette, sprite_cache,
                                       "story_actor_627.p4", "story_actor_627_mask.p4")


def bake_inn_npc_frames(palette: list[int], sprite_cache: dict[int, bytes]) -> None:
    event_objects = read_event_objects(sprite_cache)
    data = bytearray()
    mask_data = bytearray()

    for object_id in HALL_NPC_SOURCE_OBJECT_IDS:
        obj = event_objects[object_id - 1]
        sprite = load_mgo_sprite(obj["wSpriteNum"], sprite_cache)
        if sprite is None:
            raise RuntimeError(f"missing inn npc sprite {object_id}")

        if obj["nSpriteFrames"] == 3:
            frame_count = 12
        else:
            frame_count = 3

        for frame_idx in range(frame_count):
            frame = sprite_get_frame(sprite, frame_idx)
            width, height = sprite_frame_size(frame)
            if width <= 0 or height <= 0:
                raise RuntimeError(f"invalid inn npc frame {object_id}:{frame_idx}")

            draw_w, draw_h = scaled_story_sprite_size(width, height)
            mapped, floor = scale_story_sprite_layers(frame, width, height, draw_w, draw_h, palette)
            canvas = bytearray(INN_NPC_W * INN_NPC_H)
            mask_canvas = bytearray(INN_NPC_W * INN_NPC_H)
            dx = (INN_NPC_W - draw_w) // 2
            dy = INN_NPC_H - draw_h
            if dx < 0 or dy < 0:
                raise RuntimeError(f"inn npc canvas overflow {object_id}:{frame_idx}")

            blit_indexed_canvas(canvas, INN_NPC_W, INN_NPC_H, mapped, draw_w, draw_h, dx, dy)
            blit_indexed_canvas(mask_canvas, INN_NPC_W, INN_NPC_H, floor, draw_w, draw_h, dx, dy)
            data.extend(pack_4bpp(canvas, INN_NPC_W, INN_NPC_H))
            mask_data.extend(pack_4bpp(mask_canvas, INN_NPC_W, INN_NPC_H))

    (ROOT / "inn_npc.p4").write_bytes(data)
    (ROOT / "inn_npc_mask.p4").write_bytes(mask_data)
    print(f"wrote inn_npc.p4 ({len(data)} bytes)")
    print(f"wrote inn_npc_mask.p4 ({len(mask_data)} bytes)")


def bake_background(src_name: str, palette: list[int], dst_name: str) -> None:
    src = (ROOT / src_name).read_bytes()
    scaled = scale_indexed(src, FBP_W, FBP_H, SCREEN_W, SCREEN_H)
    mapped = remap_pixels(scaled, palette, preserve_zero=False)
    packed = pack_2bpp(mapped, SCREEN_W, SCREEN_H)
    (ROOT / dst_name).write_bytes(packed)
    print(f"wrote {dst_name} ({len(packed)} bytes)")


def bake_sprite(src_name: str, src_w: int, src_h: int, dst_w: int, dst_h: int,
                palette: list[int], dst_name: str) -> None:
    src = (ROOT / src_name).read_bytes()
    scaled = scale_indexed(src, src_w, src_h, dst_w, dst_h)
    mapped = remap_pixels(scaled, palette, preserve_zero=True)
    packed = pack_4bpp(mapped, dst_w, dst_h)
    (ROOT / dst_name).write_bytes(packed)
    print(f"wrote {dst_name} ({len(packed)} bytes)")


def bake_sprite_with_mask(src_name: str, src_w: int, src_h: int, dst_w: int, dst_h: int,
                          palette: list[int], dst_name: str, dst_mask_name: str) -> None:
    src = (ROOT / src_name).read_bytes()
    src_mask = bytearray(src_w * src_h)
    i = 0
    while i < src_w * src_h:
        if src[i] != 0:
            src_mask[i] = 1
        i += 1

    scaled = scale_indexed(src, src_w, src_h, dst_w, dst_h)
    mapped = remap_pixels(scaled, palette, preserve_zero=True)
    packed = pack_4bpp(mapped, dst_w, dst_h)

    scaled_mask = scale_indexed(src_mask, src_w, src_h, dst_w, dst_h)
    floor_mask = fill_mask_holes(scaled_mask, dst_w, dst_h)
    floor = build_mask_sprite(floor_mask, dst_w, dst_h, 15)
    mask_packed = pack_4bpp(floor, dst_w, dst_h)

    (ROOT / dst_name).write_bytes(packed)
    (ROOT / dst_mask_name).write_bytes(mask_packed)
    print(f"wrote {dst_name} ({len(packed)} bytes)")
    print(f"wrote {dst_mask_name} ({len(mask_packed)} bytes)")


def bake_kitchen_serve_sprite(dst_name: str, dst_mask_name: str) -> None:
    width = KITCHEN_SERVE_W
    height = KITCHEN_SERVE_H
    sprite = bytearray(width * height)
    mask = bytearray(width * height)

    def put(x: int, y: int, color: int) -> None:
        if 0 <= x < width and 0 <= y < height:
            sprite[y * width + x] = color
            if color != 0:
                mask[y * width + x] = 1

    def fill_rect(x0: int, y0: int, x1: int, y1: int, color: int) -> None:
        for yy in range(y0, y1 + 1):
            for xx in range(x0, x1 + 1):
                put(xx, yy, color)

    def fill_ellipse(cx: int, cy: int, rx: int, ry: int, color: int) -> None:
        for yy in range(cy - ry, cy + ry + 1):
            for xx in range(cx - rx, cx + rx + 1):
                dx = xx - cx
                dy = yy - cy
                if dx * dx * ry * ry + dy * dy * rx * rx <= rx * rx * ry * ry:
                    put(xx, yy, color)

    # Tray
    fill_rect(1, 7, 18, 8, 5)
    fill_rect(2, 9, 17, 10, 10)
    fill_rect(4, 11, 15, 11, 5)

    # Left dish
    fill_ellipse(6, 6, 3, 2, 15)
    fill_ellipse(6, 6, 2, 1, 10)
    put(5, 5, 0)
    put(7, 6, 5)

    # Right dish
    fill_ellipse(14, 6, 3, 2, 15)
    fill_ellipse(14, 6, 2, 1, 10)
    put(13, 5, 0)
    put(15, 6, 5)

    # Small wine pot in the middle/back.
    fill_rect(9, 2, 11, 5, 10)
    fill_rect(8, 3, 12, 4, 10)
    fill_rect(9, 1, 10, 1, 15)
    put(12, 2, 15)
    put(13, 1, 15)
    put(8, 6, 5)
    put(12, 6, 5)

    packed = pack_4bpp(sprite, width, height)
    floor_mask = fill_mask_holes(mask, width, height)
    mask_sprite = build_mask_sprite(floor_mask, width, height, 15)
    mask_packed = pack_4bpp(mask_sprite, width, height)
    (ROOT / dst_name).write_bytes(packed)
    (ROOT / dst_mask_name).write_bytes(mask_packed)
    print(f"wrote {dst_name} ({len(packed)} bytes)")
    print(f"wrote {dst_mask_name} ({len(mask_packed)} bytes)")


def bake_logo_frames(palette: list[int]) -> int:
    rng_path = ROOT / "RNG.MKF"
    surface = bytearray(FBP_W * FBP_H)
    frames = bytearray()
    frame = 0
    while True:
        compressed = read_rng_frame(rng_path, LOGO_RNG_CHUNK, frame)
        if compressed is None:
            break
        decoded = yj1_decompress(compressed, 65000)
        rng_blit(surface, decoded)
        scaled = scale_indexed(surface, FBP_W, FBP_H, SCREEN_W, SCREEN_H)
        mapped = remap_pixels(scaled, palette, preserve_zero=False)
        frames.extend(pack_2bpp(mapped, SCREEN_W, SCREEN_H))
        frame += 1

    (ROOT / "logo.p2").write_bytes(frames)
    print(f"wrote logo.p2 ({frame} frames, {len(frames)} bytes)")
    return frame


def sprite_get_frame(sprite: bytes, frame_num: int) -> bytes | None:
    if len(sprite) < 2:
        return None
    image_count = sprite[0] | (sprite[1] << 8)
    if frame_num < 0 or frame_num >= image_count:
        return None
    off_idx = frame_num * 2
    offset = (sprite[off_idx] | (sprite[off_idx + 1] << 8)) << 1
    return sprite[offset:]


def map_get_tile_frame(tiles: list[int], sprite: bytes, x: int, y: int, h: int, layer: int) -> bytes | None:
    if x < 0 or x >= 64 or y < 0 or y >= 128 or h > 1:
        return None
    d = tiles[(y * 64 + x) * 2 + h]
    if layer == 0:
        frame = (d & 0xFF) | ((d >> 4) & 0x100)
        return sprite_get_frame(sprite, frame)
    d >>= 16
    frame = ((d & 0xFF) | ((d >> 4) & 0x100)) - 1
    if frame < 0:
        return None
    return sprite_get_frame(sprite, frame)


def rle_blit(surface: bytearray, bitmap: bytes | None, dx: int, dy: int, surf_w: int, surf_h: int,
             mask: bytearray | None = None) -> None:
    if not bitmap:
        return
    if bitmap[:4] == b"\x02\x00\x00\x00":
        bitmap = bitmap[4:]
    if len(bitmap) < 4:
        return
    width = bitmap[0] | (bitmap[1] << 8)
    height = bitmap[2] | (bitmap[3] << 8)
    if width + dx <= 0 or dx >= surf_w or height + dy <= 0 or dy >= surf_h:
        return
    total = width * height
    src = bitmap[4:]
    i = 0
    ui_src_x = 0
    pos = 0
    while i < total and pos < len(src):
        t = src[pos]
        pos += 1
        if (t & 0x80) and t <= 0x80 + width:
            i += t - 0x80
            ui_src_x += t - 0x80
            if ui_src_x >= width:
                ui_src_x -= width
                dy += 1
            continue

        j = 0
        sx = ui_src_x
        x = dx + ui_src_x
        y = dy
        while j < t and pos + j < len(src):
            if y < 0:
                j += -y * width
                y = 0
            elif y >= surf_h:
                return
            if x < 0:
                j += -x
                if j >= t:
                    break
                sx += -x
                x = 0
            elif x >= surf_w:
                j += width - sx
                x -= sx
                sx = 0
                y += 1
                if y >= surf_h:
                    return
                continue

            k = t - j
            if surf_w - x < k:
                k = surf_w - x
            if width - sx < k:
                k = width - sx
            for n in range(k):
                idx = y * surf_w + x + n
                surface[idx] = src[pos + j + n]
                if mask is not None:
                    mask[idx] = 1
            j += k
            x += k
            sx += k
            if sx >= width:
                sx -= width
                x -= width
                y += 1
                if y >= surf_h:
                    return
        i += t
        ui_src_x += t
        while ui_src_x >= width:
            ui_src_x -= width
            dy += 1
        pos += t


def render_scene_surface_size(scene_num: int, view_x: int, view_y: int, surf_w: int, surf_h: int) -> tuple[int, bytearray]:
    map_num = scene_map_num(scene_num)
    map_chunk = read_mkf_chunk(ROOT / "MAP.MKF", map_num)
    map_bytes = yj1_decompress(map_chunk, 128 * 64 * 2 * 4)
    tiles = list(struct.unpack('<' + 'I' * (len(map_bytes) // 4), map_bytes))
    tile_sprite = read_mkf_chunk(ROOT / "GOP.MKF", map_num)
    surface = bytearray(surf_w * surf_h)

    sx = view_x // 32 - 1
    dx = (view_x + surf_w) // 32 + 2
    sy = view_y // 16 - 1
    dy = (view_y + surf_h) // 16 + 2
    y_pos = sy * 16 - 8 - view_y
    for y in range(sy, dy):
        for h in range(2):
            x_pos = sx * 32 + h * 16 - 16 - view_x
            for x in range(sx, dx):
                bmp = map_get_tile_frame(tiles, tile_sprite, x, y, h, 0)
                if bmp is None:
                    bmp = map_get_tile_frame(tiles, tile_sprite, 0, 0, 0, 0)
                rle_blit(surface, bmp, x_pos, y_pos, surf_w, surf_h)
                bmp = map_get_tile_frame(tiles, tile_sprite, x, y, h, 1)
                if bmp is not None:
                    rle_blit(surface, bmp, x_pos, y_pos, surf_w, surf_h)
                x_pos += 32
            y_pos += 8

    return map_num, surface


def render_scene_surface(scene_num: int, view_x: int, view_y: int) -> tuple[int, bytearray]:
    return render_scene_surface_size(scene_num, view_x, view_y, FBP_W, FBP_H)


def render_default_scene_surface(view_x: int, view_y: int) -> tuple[int, bytearray]:
    return render_scene_surface(STORY_SCENE_NUM, view_x, view_y)


def render_initial_scene(palette: list[int]) -> None:
    map_num, surface = render_default_scene_surface(STORY_VIEW_X, STORY_VIEW_Y)

    scaled = scale_indexed(surface, FBP_W, FBP_H, SCREEN_W, SCREEN_H)
    mapped = remap_pixels(scaled, palette, preserve_zero=False)
    packed = pack_2bpp(mapped, SCREEN_W, SCREEN_H)
    (ROOT / "story_scene.p2").write_bytes(packed)
    print(f"wrote story_scene.p2 (map {map_num}, {len(packed)} bytes)")


def bake_dream_frames(palette: list[int]) -> None:
    frames = bytearray()

    for sprite_num, frame_num, repeat in DREAM_FRAMES:
        sprite = yj1_decompress(read_mkf_chunk(ROOT / "MGO.MKF", sprite_num), 65000)
        frame = sprite_get_frame(sprite, frame_num)
        if frame is None:
            continue
        test = frame[4:] if frame[:4] == b"\x02\x00\x00\x00" else frame
        width = test[0] | (test[1] << 8)
        height = test[2] | (test[3] << 8)
        dx = 160 - width // 2
        dy = 122 - height
        for _ in range(repeat):
            # 梦境阶段只保留人物，不再叠客栈底图。
            surface = bytearray(FBP_W * FBP_H)
            rle_blit(surface, frame, dx, dy, FBP_W, FBP_H)
            scaled = scale_indexed(surface, FBP_W, FBP_H, SCREEN_W, SCREEN_H)
            mapped = remap_pixels(scaled, palette, preserve_zero=False)
            frames.extend(pack_2bpp(mapped, SCREEN_W, SCREEN_H))

    (ROOT / "dream.p2").write_bytes(frames)
    print(f"wrote dream.p2 ({len(frames) // ((SCREEN_W // 4) * SCREEN_H)} frames, {len(frames)} bytes)")


def main() -> None:
    pat_path = ROOT / "PAT.MKF"
    menu_palette = build_gray_palette(read_mkf_chunk(pat_path, MENU_PALETTE_CHUNK))
    splash_palette = build_gray_palette(read_mkf_chunk(pat_path, SPLASH_PALETTE_CHUNK))
    logo_palette = build_gray_palette(read_mkf_chunk(pat_path, LOGO_PALETTE_CHUNK))

    sprite_cache: dict[int, bytes] = {}
    story_frames: list[bytearray] = []
    intro_entry = read_scene_entry(STORY_SCENE_NUM)[1]
    initial_state = create_story_initial_state(sprite_cache)
    story_pages, intro_final_frame, intro_final_state = build_story_sequence_assets(
        intro_entry, menu_palette, initial_state, sprite_cache, story_frames)
    apply_intro_page_pose_overrides(story_pages)
    bake_scene_autoscript_report(STORY_SCENE_NUM, initial_state["event_objects"])
    emit_autoscript_data(STORY_SCENE_NUM, initial_state["event_objects"])
    nudge_pages, nudge_final_frame, nudge_final_state = build_story_sequence_assets(
        STORY_NUDGE_SCRIPT, menu_palette, intro_final_state, sprite_cache, story_frames)
    apply_nudge_page_pose_overrides(nudge_pages)
    hall_frame, hall_state = build_story_transition_frame(4475, menu_palette, nudge_final_state, sprite_cache, story_frames)
    hall_pages, hall_final_frame, hall_final_state = build_story_sequence_assets(
        4701, menu_palette, hall_state, sprite_cache, story_frames, 57, 1, 1)
    task_pages, task_final_frame, task_final_state = build_story_sequence_assets(
        4771, menu_palette, hall_final_state, sprite_cache, story_frames, 57, 1)
    apply_hall_page_pose_overrides(hall_pages, task_pages)
    serve_prompt_pages, _, serve_prompt_state = build_story_sequence_assets(
        STORY_SERVE_PROMPT_SCRIPT, menu_palette, task_final_state, sprite_cache, story_frames, 57)
    serve_leader_pages, _, serve_leader_state = build_story_sequence_assets(
        STORY_SERVE_LEADER_SCRIPT, menu_palette, serve_prompt_state, sprite_cache, story_frames, 25)
    serve_room_pages, _, serve_room_state = build_story_sequence_assets(
        STORY_SERVE_ROOM_SCRIPT, menu_palette, serve_leader_state, sprite_cache, story_frames, 27, 1, 1)
    serve_overhear_pages, serve_final_frame, serve_final_state = build_story_sequence_assets(
        STORY_SERVE_OVERHEAR_SCRIPT, menu_palette, serve_room_state, sprite_cache, story_frames, 26)
    serve_pages = serve_prompt_pages + serve_leader_pages + serve_room_pages + serve_overhear_pages
    drunk_pages0, _, drunk_state0 = build_story_sequence_assets(
        5020, menu_palette, serve_final_state, sprite_cache, story_frames, 63, 1, 1)
    drunk_pages1, _, drunk_state1 = build_story_sequence_assets(
        5054, menu_palette, drunk_state0, sprite_cache, story_frames, 63, 1, 1)
    drunk_pages2, drunk_final_frame, drunk_final_state = build_story_sequence_assets(
        5070, menu_palette, drunk_state1, sprite_cache, story_frames, 63, 1, 1)
    drunk_pages = drunk_pages0 + drunk_pages1 + drunk_pages2
    shrimp_pages, shrimp_final_frame, _ = build_story_sequence_assets(
        5157, menu_palette, drunk_final_state, sprite_cache, story_frames, 63, 1, 1)
    linger_aunt_pages, _, linger_aunt_state = build_story_sequence_assets(
        STORY_POST_SHRIMP_AUNT_SCRIPT, menu_palette, drunk_final_state, sprite_cache, story_frames, 57)
    linger_leader_pages, _, linger_leader_state = build_story_sequence_assets(
        STORY_POST_SHRIMP_LEADER_SCRIPT, menu_palette, linger_aunt_state, sprite_cache, story_frames, 60)
    linger_lackey_pages, _, linger_lackey_state = build_story_sequence_assets(
        STORY_POST_SHRIMP_LACKEY_SCRIPT, menu_palette, linger_leader_state, sprite_cache, story_frames, 61)
    linger_food_pages, linger_final_frame, _ = build_story_sequence_assets(
        STORY_POST_SHRIMP_FOOD_LACKEY_SCRIPT, menu_palette, linger_lackey_state, sprite_cache, story_frames, 62)
    linger_pages = linger_aunt_pages + linger_leader_pages + linger_lackey_pages + linger_food_pages

    hall_group_cx, hall_group_cy = 1268, 1366
    hall_group_frame = snapshot_story_staged_frame(
        hall_state, menu_palette, sprite_cache, story_frames, hall_group_cx, hall_group_cy)
    hall_miao_cx, hall_miao_cy = 1268, 1366
    hall_miao_frame = snapshot_story_staged_frame(
        hall_state, menu_palette, sprite_cache, story_frames, hall_miao_cx, hall_miao_cy,
        {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 3, "wCurrentFrameNum": 0}, 62: {"wDirection": 2, "wCurrentFrameNum": 0}})
    hall_reward_cx, hall_reward_cy = 1268, 1366
    hall_reward_frame = snapshot_story_staged_frame(
        hall_final_state, menu_palette, sprite_cache, story_frames, hall_reward_cx, hall_reward_cy,
        {57: {"wDirection": 1, "wCurrentFrameNum": 0}})
    drunk_door_cx, drunk_door_cy = center_from_view(1088, 1576)
    drunk_door_frame = snapshot_story_staged_frame(
        hall_final_state, menu_palette, sprite_cache, story_frames, drunk_door_cx, drunk_door_cy,
        {63: {"sState": 2, "wDirection": 0, "wCurrentFrameNum": 0}})
    drunk_drink_frame = snapshot_story_staged_frame(
        hall_final_state, menu_palette, sprite_cache, story_frames, drunk_door_cx, drunk_door_cy,
        {63: {"sState": 2, "wDirection": 0, "wCurrentFrameNum": 2}})
    drunk_gone_frame = snapshot_story_staged_frame(
        drunk_final_state, menu_palette, sprite_cache, story_frames, drunk_door_cx, drunk_door_cy)
    shrimp_aunt_frame = snapshot_story_staged_frame(
        drunk_final_state, menu_palette, sprite_cache, story_frames, hall_group_cx, hall_group_cy,
        {57: {"wDirection": 1, "wCurrentFrameNum": 0}})
    shrimp_money_frame = snapshot_story_staged_frame(
        drunk_final_state, menu_palette, sprite_cache, story_frames, hall_group_cx, hall_group_cy,
        {57: {"wDirection": 1, "wCurrentFrameNum": 1}})
    shrimp_sendoff_frame = snapshot_story_staged_frame(
        drunk_final_state, menu_palette, sprite_cache, story_frames, hall_reward_cx, hall_reward_cy,
        {57: {"wDirection": 1, "wCurrentFrameNum": 0}})
    linger_aunt_cx, linger_aunt_cy = center_from_view(1200, 1344)
    linger_aunt_frame = snapshot_story_staged_frame(
        hall_final_state, menu_palette, sprite_cache, story_frames, linger_aunt_cx, linger_aunt_cy,
        {57: {"wDirection": 1, "wCurrentFrameNum": 1}})
    linger_leader_frame = snapshot_story_staged_frame(
        linger_aunt_state, menu_palette, sprite_cache, story_frames, hall_miao_cx, hall_miao_cy,
        {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 3, "wCurrentFrameNum": 0}, 62: {"wDirection": 2, "wCurrentFrameNum": 0}})
    linger_lackey_frame = snapshot_story_staged_frame(
        linger_leader_state, menu_palette, sprite_cache, story_frames, hall_miao_cx, hall_miao_cy,
        {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 0, "wCurrentFrameNum": 0}, 62: {"wDirection": 2, "wCurrentFrameNum": 0}})
    linger_food_cx, linger_food_cy = center_from_view(1200, 1336)
    linger_food_frame = snapshot_story_staged_frame(
        linger_lackey_state, menu_palette, sprite_cache, story_frames, linger_food_cx, linger_food_cy,
        {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 3, "wCurrentFrameNum": 0}, 62: {"wDirection": 0, "wCurrentFrameNum": 0}})

    intro_room_hub_state = advance_story_state_until(intro_entry, 8122, initial_state)
    nudge_room_hub_state = advance_story_state_until(STORY_NUDGE_SCRIPT, 4506, intro_final_state)
    intro_room_hub_state["event_objects"][10]["sState"] = 0
    nudge_room_hub_state["event_objects"][10]["sState"] = 0
    storage_room_state = create_scene_hub_state(1, 304, 264, sprite_cache)
    aunt_room_state = create_scene_hub_state(1, 1088, 992, sprite_cache)
    corridor_room_left_state = create_scene_hub_state(1, 496, 1160, sprite_cache)
    corridor_room_right_state = create_scene_hub_state(1, 1088, 992, sprite_cache)
    outside_state = create_scene_hub_state(4, 832, 1568, sprite_cache)
    room_intro_mask = build_room_walk_mask(intro_room_hub_state)
    room_nudge_mask = build_room_walk_mask(nudge_room_hub_state)
    storage_room_mask = build_room_walk_mask(storage_room_state)
    aunt_room_mask = build_room_walk_mask(aunt_room_state)
    corridor_room_left_mask = build_scene_walk_mask([corridor_room_left_state], True, (448, 704, 1136, 1408))
    corridor_room_right_mask = build_room_walk_mask(corridor_room_right_state)
    # 客栈外当前仍先保留像素级 world mask，但把 flood-fill 边界放大到
    # 能覆盖客栈门外整块活动范围，避免之前只围着门口裁出一小块导致可走区不完整。
    outside_mask = build_scene_walk_mask([outside_state], False, (640, 1600, 1408, 1952))
    room_intro_pan = build_room_pan_surface(intro_room_hub_state, menu_palette, sprite_cache, room_intro_mask, "room_intro_hub_big.p2")
    room_nudge_pan = build_room_pan_surface(nudge_room_hub_state, menu_palette, sprite_cache, room_nudge_mask, "room_nudge_hub_big.p2")
    storage_room_pan = build_room_pan_surface(storage_room_state, menu_palette, sprite_cache, storage_room_mask, "storage_room_big.p2")
    aunt_room_pan = build_room_pan_surface(aunt_room_state, menu_palette, sprite_cache, aunt_room_mask, "aunt_room_big.p2")
    corridor_room_left_pan = build_room_pan_surface(corridor_room_left_state, menu_palette, sprite_cache, corridor_room_left_mask, "corridor_room_left_big.p2")
    corridor_room_right_pan = build_room_pan_surface(corridor_room_right_state, menu_palette, sprite_cache, corridor_room_right_mask, "corridor_room_right_big.p2")
    outside_pan = build_scene_pan_surface(outside_state, menu_palette, sprite_cache, outside_mask, "outside_hub_big.p2")
    hall_reward_state = apply_object_updates(hall_final_state, {57: {"wDirection": 1, "wCurrentFrameNum": 0}})
    hall_drunk_state = apply_object_updates(hall_final_state, {63: {"sState": 2, "wDirection": 0, "wCurrentFrameNum": 0}})
    hall_drunk_mask_state = clone_story_state(hall_drunk_state)
    hall_drunk_mask_state["view_x"] = 1024 - 160
    hall_drunk_mask_state["view_y"] = 1682 - 112
    hall_drunk_door_mask_state = clone_story_state(hall_drunk_state)
    hall_drunk_door_mask_state["view_x"] = 1088 - 160
    hall_drunk_door_mask_state["view_y"] = 1576 - 112
    # scene 3 不只有客栈大厅这一个子场景，因此这里在“客栈大厅”的 world-space 包围盒里，
    # 用多个代表性视口做真实 flood-fill，覆盖大厅中央、楼梯口和酒剑仙门口的整块可走区。
    hall_mask_full = build_scene_walk_mask(
        [hall_final_state, serve_final_state, hall_drunk_mask_state, hall_drunk_door_mask_state],
        False,
        (824, 2046, 1072, 2046))
    hall_mask = build_tile_half_mask_from_world_mask(hall_mask_full)
    hall_pan_mask = slice_scene_mask(hall_mask_full, 1024, 2046, 1072, 2046)
    hall_west_mask = slice_scene_mask(hall_mask_full, 824, 1022, 1072, 2046)
    hall_shrimp_state = apply_object_updates(drunk_final_state, {57: {"wDirection": 1, "wCurrentFrameNum": 0}})
    hall_linger_leader_state = apply_object_updates(linger_aunt_state, {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 3, "wCurrentFrameNum": 0}, 62: {"wDirection": 2, "wCurrentFrameNum": 0}})
    hall_linger_lackey_state = apply_object_updates(linger_leader_state, {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 0, "wCurrentFrameNum": 0}, 62: {"wDirection": 2, "wCurrentFrameNum": 0}})
    hall_linger_food_state = apply_object_updates(linger_lackey_state, {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 3, "wCurrentFrameNum": 0}, 62: {"wDirection": 0, "wCurrentFrameNum": 0}})
    hall_pan = build_scene_pan_surface(hall_reward_state, menu_palette, sprite_cache, hall_pan_mask, "hall_reward_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    hall_west_pan = build_scene_pan_surface(hall_reward_state, menu_palette, sprite_cache, hall_west_mask, "hall_reward_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(serve_prompt_state, menu_palette, sprite_cache, hall_pan_mask, "hall_task_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(serve_prompt_state, menu_palette, sprite_cache, hall_west_mask, "hall_task_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(serve_final_state, menu_palette, sprite_cache, hall_pan_mask, "hall_serve_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(serve_final_state, menu_palette, sprite_cache, hall_west_mask, "hall_serve_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_drunk_state, menu_palette, sprite_cache, hall_pan_mask, "hall_drunk_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_drunk_state, menu_palette, sprite_cache, hall_west_mask, "hall_drunk_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_shrimp_state, menu_palette, sprite_cache, hall_pan_mask, "hall_shrimp_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_shrimp_state, menu_palette, sprite_cache, hall_west_mask, "hall_shrimp_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_linger_leader_state, menu_palette, sprite_cache, hall_pan_mask, "hall_linger_leader_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_linger_leader_state, menu_palette, sprite_cache, hall_west_mask, "hall_linger_leader_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_linger_lackey_state, menu_palette, sprite_cache, hall_pan_mask, "hall_linger_lackey_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_linger_lackey_state, menu_palette, sprite_cache, hall_west_mask, "hall_linger_lackey_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_linger_food_state, menu_palette, sprite_cache, hall_pan_mask, "hall_linger_food_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    build_scene_pan_surface(hall_linger_food_state, menu_palette, sprite_cache, hall_west_mask, "hall_linger_food_west_hub_big.p2", HALL_NPC_SOURCE_OBJECT_IDS)
    (ROOT / "room_intro_walk_mask.bin").write_bytes(room_intro_mask["world_mask"])
    (ROOT / "room_nudge_walk_mask.bin").write_bytes(room_nudge_mask["world_mask"])
    (ROOT / "storage_room_walk_mask.bin").write_bytes(storage_room_mask["world_mask"])
    (ROOT / "aunt_room_walk_mask.bin").write_bytes(aunt_room_mask["world_mask"])
    (ROOT / "corridor_room_left_walk_mask.bin").write_bytes(corridor_room_left_mask["world_mask"])
    (ROOT / "hall_walk_mask.bin").write_bytes(hall_mask["world_mask"])
    (ROOT / "hall_west_walk_mask.bin").write_bytes(hall_west_mask["world_mask"])
    (ROOT / "outside_walk_mask.bin").write_bytes(outside_mask["world_mask"])
    hub_intro_final_cx, hub_intro_final_cy = center_from_view(intro_room_hub_state["view_x"], intro_room_hub_state["view_y"])
    hub_nudge_final_cx, hub_nudge_final_cy = center_from_view(nudge_room_hub_state["view_x"], nudge_room_hub_state["view_y"])
    hub_intro_final_frame = snapshot_story_staged_frame(
        intro_room_hub_state, menu_palette, sprite_cache, story_frames, hub_intro_final_cx, hub_intro_final_cy, include_player=False)
    hub_nudge_final_frame = snapshot_story_staged_frame(
        nudge_room_hub_state, menu_palette, sprite_cache, story_frames, hub_nudge_final_cx, hub_nudge_final_cy, include_player=False)
    hub_task_final_frame = snapshot_story_staged_frame(
        serve_prompt_state, menu_palette, sprite_cache, story_frames, hall_group_cx, hall_group_cy, include_player=False)
    hub_serve_final_frame = snapshot_story_staged_frame(
        serve_final_state, menu_palette, sprite_cache, story_frames, hall_group_cx, hall_group_cy, include_player=False)
    hub_hall_frame = snapshot_story_staged_frame(
        hall_state, menu_palette, sprite_cache, story_frames, hall_group_cx, hall_group_cy, include_player=False)
    hub_hall_reward_frame = snapshot_story_staged_frame(
        hall_final_state, menu_palette, sprite_cache, story_frames, hall_reward_cx, hall_reward_cy,
        {57: {"wDirection": 1, "wCurrentFrameNum": 0}}, include_player=False)
    hub_drunk_door_frame = snapshot_story_staged_frame(
        hall_final_state, menu_palette, sprite_cache, story_frames, drunk_door_cx, drunk_door_cy,
        {63: {"sState": 2, "wDirection": 0, "wCurrentFrameNum": 0}}, include_player=False)
    hub_shrimp_aunt_frame = snapshot_story_staged_frame(
        drunk_final_state, menu_palette, sprite_cache, story_frames, hall_group_cx, hall_group_cy,
        {57: {"wDirection": 1, "wCurrentFrameNum": 0}}, include_player=False)
    hub_linger_leader_frame = snapshot_story_staged_frame(
        linger_aunt_state, menu_palette, sprite_cache, story_frames, hall_miao_cx, hall_miao_cy,
        {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 3, "wCurrentFrameNum": 0}, 62: {"wDirection": 2, "wCurrentFrameNum": 0}}, include_player=False)
    hub_linger_lackey_frame = snapshot_story_staged_frame(
        linger_leader_state, menu_palette, sprite_cache, story_frames, hall_miao_cx, hall_miao_cy,
        {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 0, "wCurrentFrameNum": 0}, 62: {"wDirection": 2, "wCurrentFrameNum": 0}}, include_player=False)
    hub_linger_food_frame = snapshot_story_staged_frame(
        linger_lackey_state, menu_palette, sprite_cache, story_frames, linger_food_cx, linger_food_cy,
        {60: {"wDirection": 2, "wCurrentFrameNum": 0}, 61: {"wDirection": 3, "wCurrentFrameNum": 0}, 62: {"wDirection": 0, "wCurrentFrameNum": 0}}, include_player=False)

    intro_walkout_checkpoints = snapshot_story_script_checkpoints(
        intro_entry, menu_palette, initial_state, sprite_cache, story_frames,
        [8088, 8090, 8092, 8094])
    intro_walkout_frames = [intro_walkout_checkpoints[pc] for pc in (8088, 8090, 8092, 8094) if pc in intro_walkout_checkpoints]
    intro_aunt_walk_state = advance_story_state_until(intro_entry, 8060, initial_state)
    intro_aunt_walkout_frames = [story_pages[15]["frame_idx"]]
    intro_aunt_walkout_frames.append(snapshot_story_staged_frame(
        intro_aunt_walk_state, menu_palette, sprite_cache, story_frames, 1312, 288,
        {11: {"x": 1292, "y": 306, "wDirection": 2, "wCurrentFrameNum": 0},
         12: {"sState": 0}}))
    intro_aunt_walkout_frames.append(snapshot_story_staged_frame(
        intro_aunt_walk_state, menu_palette, sprite_cache, story_frames, 1312, 288,
        {11: {"x": 1304, "y": 302, "wDirection": 2, "wCurrentFrameNum": 1},
         12: {"sState": 0}}))
    intro_aunt_walkout_frames.append(snapshot_story_staged_frame(
        intro_aunt_walk_state, menu_palette, sprite_cache, story_frames, 1312, 288,
        {11: {"x": 1316, "y": 299, "wDirection": 2, "wCurrentFrameNum": 3},
         12: {"sState": 0}}))
    intro_aunt_walkout_frames.append(story_pages[16]["frame_idx"])

    story_face_ids = sorted({page["face"] for group in (story_pages, nudge_pages, hall_pages, task_pages,
                                                         serve_pages, drunk_pages, shrimp_pages, linger_pages)
                             for page in group if page.get("face", 0) > 0})

    for idx in range(0, 3):
        hall_pages[idx]["frame_idx"] = hall_group_frame
    for idx in range(3, 8):
        hall_pages[idx]["frame_idx"] = hall_miao_frame
    for idx in range(8, len(hall_pages)):
        hall_pages[idx]["frame_idx"] = hall_reward_frame
    hall_final_frame = hall_reward_frame

    task_final_frame = serve_pages[0]["frame_idx"]

    for idx in range(0, 10):
        drunk_pages[idx]["frame_idx"] = drunk_door_frame
    for idx in range(10, 22):
        drunk_pages[idx]["frame_idx"] = drunk_drink_frame
    for idx in range(22, 23):
        drunk_pages[idx]["frame_idx"] = drunk_gone_frame
    for idx in range(23, len(drunk_pages)):
        drunk_pages[idx]["frame_idx"] = shrimp_aunt_frame
    drunk_final_frame = shrimp_aunt_frame

    for idx in range(0, 1):
        shrimp_pages[idx]["frame_idx"] = shrimp_aunt_frame
    for idx in range(1, 2):
        shrimp_pages[idx]["frame_idx"] = shrimp_money_frame
    for idx in range(2, 5):
        shrimp_pages[idx]["frame_idx"] = shrimp_sendoff_frame
    for idx in range(5, len(shrimp_pages)):
        shrimp_pages[idx]["frame_idx"] = shrimp_aunt_frame
    shrimp_final_frame = shrimp_aunt_frame

    for idx in range(len(linger_aunt_pages)):
        linger_pages[idx]["frame_idx"] = linger_aunt_frame
    for idx in range(len(linger_aunt_pages), len(linger_aunt_pages) + len(linger_leader_pages)):
        linger_pages[idx]["frame_idx"] = linger_leader_frame
    for idx in range(len(linger_aunt_pages) + len(linger_leader_pages), len(linger_aunt_pages) + len(linger_leader_pages) + len(linger_lackey_pages)):
        linger_pages[idx]["frame_idx"] = linger_lackey_frame
    for idx in range(len(linger_aunt_pages) + len(linger_leader_pages) + len(linger_lackey_pages), len(linger_pages)):
        linger_pages[idx]["frame_idx"] = linger_food_frame
    linger_final_frame = linger_food_frame

    story_frames, frame_values = compact_story_frames(
        story_frames,
        [story_pages, nudge_pages, hall_pages, task_pages, serve_pages, drunk_pages, shrimp_pages, linger_pages],
        {
            "intro_final_frame": intro_final_frame,
            "nudge_final_frame": nudge_final_frame,
            "hall_frame": hall_frame,
            "hall_final_frame": hall_final_frame,
            "task_final_frame": task_final_frame,
            "serve_final_frame": serve_final_frame,
            "drunk_final_frame": drunk_final_frame,
            "shrimp_final_frame": shrimp_final_frame,
            "linger_final_frame": linger_final_frame,
            "hall_group_frame": hall_group_frame,
            "hall_miao_frame": hall_miao_frame,
            "hall_reward_frame": hall_reward_frame,
            "drunk_door_frame": drunk_door_frame,
            "drunk_gone_frame": drunk_gone_frame,
            "shrimp_aunt_frame": shrimp_aunt_frame,
            "shrimp_money_frame": shrimp_money_frame,
            "shrimp_sendoff_frame": shrimp_sendoff_frame,
            "linger_aunt_frame": linger_aunt_frame,
            "linger_leader_frame": linger_leader_frame,
            "linger_lackey_frame": linger_lackey_frame,
            "linger_food_frame": linger_food_frame,
            "hub_intro_final_frame": hub_intro_final_frame,
            "hub_nudge_final_frame": hub_nudge_final_frame,
            "hub_task_final_frame": hub_task_final_frame,
            "hub_serve_final_frame": hub_serve_final_frame,
            "hub_hall_frame": hub_hall_frame,
            "hub_hall_reward_frame": hub_hall_reward_frame,
            "hub_drunk_door_frame": hub_drunk_door_frame,
            "hub_shrimp_aunt_frame": hub_shrimp_aunt_frame,
            "hub_linger_leader_frame": hub_linger_leader_frame,
            "hub_linger_lackey_frame": hub_linger_lackey_frame,
            "hub_linger_food_frame": hub_linger_food_frame,
            **{f"intro_walkout_frame_{idx}": frame for idx, frame in enumerate(intro_walkout_frames)},
            **{f"intro_aunt_walkout_frame_{idx}": frame for idx, frame in enumerate(intro_aunt_walkout_frames)},
        },
    )
    intro_final_frame = frame_values["intro_final_frame"]
    nudge_final_frame = frame_values["nudge_final_frame"]
    hall_frame = frame_values["hall_frame"]
    hall_final_frame = frame_values["hall_final_frame"]
    task_final_frame = frame_values["task_final_frame"]
    serve_final_frame = frame_values["serve_final_frame"]
    drunk_final_frame = frame_values["drunk_final_frame"]
    shrimp_final_frame = frame_values["shrimp_final_frame"]
    linger_final_frame = frame_values["linger_final_frame"]
    hall_group_frame = frame_values["hall_group_frame"]
    hall_miao_frame = frame_values["hall_miao_frame"]
    hall_reward_frame = frame_values["hall_reward_frame"]
    drunk_door_frame = frame_values["drunk_door_frame"]
    drunk_gone_frame = frame_values["drunk_gone_frame"]
    shrimp_aunt_frame = frame_values["shrimp_aunt_frame"]
    shrimp_money_frame = frame_values["shrimp_money_frame"]
    shrimp_sendoff_frame = frame_values["shrimp_sendoff_frame"]
    linger_aunt_frame = frame_values["linger_aunt_frame"]
    linger_leader_frame = frame_values["linger_leader_frame"]
    linger_lackey_frame = frame_values["linger_lackey_frame"]
    linger_food_frame = frame_values["linger_food_frame"]
    hub_intro_final_frame = frame_values["hub_intro_final_frame"]
    hub_nudge_final_frame = frame_values["hub_nudge_final_frame"]
    hub_task_final_frame = frame_values["hub_task_final_frame"]
    hub_serve_final_frame = frame_values["hub_serve_final_frame"]
    hub_hall_frame = frame_values["hub_hall_frame"]
    hub_hall_reward_frame = frame_values["hub_hall_reward_frame"]
    hub_drunk_door_frame = frame_values["hub_drunk_door_frame"]
    hub_shrimp_aunt_frame = frame_values["hub_shrimp_aunt_frame"]
    hub_linger_leader_frame = frame_values["hub_linger_leader_frame"]
    hub_linger_lackey_frame = frame_values["hub_linger_lackey_frame"]
    hub_linger_food_frame = frame_values["hub_linger_food_frame"]
    intro_walkout_frames = [frame_values[f"intro_walkout_frame_{idx}"] for idx in range(len(intro_walkout_frames))]
    intro_aunt_walkout_frames = [frame_values[f"intro_aunt_walkout_frame_{idx}"] for idx in range(len(intro_aunt_walkout_frames))]

    bake_story_overlay_pages(story_pages, menu_palette, sprite_cache, story_frames, (9, 11, 12),
                             "intro_overlay.p4", "intro_overlay_mask.p4")
    bake_story_overlay_pages(nudge_pages, menu_palette, sprite_cache, story_frames, (9, 11, 12),
                             "nudge_overlay.p4", "nudge_overlay_mask.p4")
    bake_story_overlay_pages(hall_pages, menu_palette, sprite_cache, story_frames, (57, 60, 61, 62, 63),
                             "hall_overlay.p4", "hall_overlay_mask.p4")
    bake_story_overlay_pages(task_pages, menu_palette, sprite_cache, story_frames, (57, 60, 61, 62, 63),
                             "task_overlay.p4", "task_overlay_mask.p4")

    emit_story_data(
        story_pages,
        intro_final_frame,
        nudge_pages,
        nudge_final_frame,
        hall_frame,
        hall_pages,
        hall_final_frame,
        task_pages,
        task_final_frame,
        serve_pages,
        serve_final_frame,
        drunk_pages,
        drunk_final_frame,
        shrimp_pages,
        shrimp_final_frame,
        linger_pages,
        linger_final_frame,
        hall_group_frame,
        hall_miao_frame,
        hall_reward_frame,
        drunk_door_frame,
        drunk_gone_frame,
        shrimp_aunt_frame,
        shrimp_money_frame,
        shrimp_sendoff_frame,
        linger_aunt_frame,
        linger_leader_frame,
        linger_lackey_frame,
        linger_food_frame,
        hub_intro_final_frame,
        hub_nudge_final_frame,
        hub_task_final_frame,
        hub_serve_final_frame,
        hub_hall_frame,
        hub_hall_reward_frame,
        hub_drunk_door_frame,
        hub_shrimp_aunt_frame,
        hub_linger_leader_frame,
        hub_linger_lackey_frame,
        hub_linger_food_frame,
        intro_walkout_frames,
        intro_aunt_walkout_frames,
        room_intro_mask,
        room_nudge_mask,
        storage_room_mask,
        aunt_room_mask,
        corridor_room_left_mask,
        corridor_room_right_mask,
        room_intro_pan,
        room_nudge_pan,
        storage_room_pan,
        aunt_room_pan,
        corridor_room_left_pan,
        corridor_room_right_pan,
        hall_mask,
        hall_pan,
        outside_mask,
        outside_pan,
        hall_west_mask,
        hall_west_pan,
        initial_state,
    )

    bake_story_intro_frames(story_frames)
    bake_story_faces(story_face_ids, menu_palette)
    bake_story_actor_frames(menu_palette, sprite_cache)
    bake_inn_npc_frames(menu_palette, sprite_cache)

    logo_frames = bake_logo_frames(logo_palette)
    (ROOT / "logo_count.txt").write_text(f"{logo_frames}\n")
    render_initial_scene(menu_palette)
    bake_dream_frames(menu_palette)

    bake_background("splash_up.raw", splash_palette, "splash_up.p2")
    bake_background("splash_down.raw", splash_palette, "splash_down.p2")
    bake_background("menu_bg.raw", menu_palette, "menu_bg.p2")

    bake_sprite_with_mask("title_00_62x187.raw", TITLE_W, TITLE_H, TITLE_DST_W, TITLE_DST_H,
                          splash_palette, "title.p4", "title_mask.p4")
    bake_kitchen_serve_sprite("kitchen_serve.p4", "kitchen_serve_mask.p4")

    for i in range(8):
        src = f"crane_{i:02d}_30x32.raw"
        bake_sprite(src, CRANE_W, CRANE_H, 10, 10, splash_palette, f"crane_s{i}.p4")
        bake_sprite(src, CRANE_W, CRANE_H, 12, 12, splash_palette, f"crane_m{i}.p4")
        bake_sprite(src, CRANE_W, CRANE_H, 15, 16, splash_palette, f"crane_l{i}.p4")

    scene1_enter_script = read_scene_entry(1)[1]
    scene4_enter_script = read_scene_entry(4)[1]
    scene1_enter_prelude = extract_original_enter_prelude(scene1_enter_script)
    scene1_enter_dialog0 = extract_first_original_dialog_chunk(scene1_enter_script)
    scene1_enter_stage0 = extract_original_sequence_until(scene1_enter_script, 8023)
    scene1_enter_stage1 = extract_original_sequence_until(scene1_enter_script, 8122)
    scene1_enter_stage2 = extract_original_sequence_until(scene1_enter_script, 8144)
    scene4_enter_prelude = extract_original_enter_prelude(scene4_enter_script) if scene4_enter_script else []
    autoscript_objects = collect_autoscript_objects(STORY_SCENE_NUM, initial_state["event_objects"])

    asset_packages = []
    asset_packages.append(write_asset_package("PALMAP.IDX", "PALMAP.DAT", [
        {"id": 10001, "name": "PAL_ASSET_SCENE_ROOM_INTRO_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "room_intro_hub_big.p2", "width": room_intro_pan["width"], "height": room_intro_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10002, "name": "PAL_ASSET_SCENE_ROOM_NUDGE_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "room_nudge_hub_big.p2", "width": room_nudge_pan["width"], "height": room_nudge_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10003, "name": "PAL_ASSET_SCENE_STORAGE_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "storage_room_big.p2", "width": storage_room_pan["width"], "height": storage_room_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10004, "name": "PAL_ASSET_SCENE_AUNT_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "aunt_room_big.p2", "width": aunt_room_pan["width"], "height": aunt_room_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10005, "name": "PAL_ASSET_SCENE_CORRIDOR_LEFT_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "corridor_room_left_big.p2", "width": corridor_room_left_pan["width"], "height": corridor_room_left_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10006, "name": "PAL_ASSET_SCENE_CORRIDOR_RIGHT_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "corridor_room_right_big.p2", "width": corridor_room_right_pan["width"], "height": corridor_room_right_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10007, "name": "PAL_ASSET_SCENE_HALL_REWARD_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_reward_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10008, "name": "PAL_ASSET_SCENE_HALL_TASK_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_task_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10009, "name": "PAL_ASSET_SCENE_HALL_SERVE_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_serve_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10010, "name": "PAL_ASSET_SCENE_HALL_DRUNK_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_drunk_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10011, "name": "PAL_ASSET_SCENE_HALL_SHRIMP_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_shrimp_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10012, "name": "PAL_ASSET_SCENE_HALL_LINGER_LEADER_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_linger_leader_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10013, "name": "PAL_ASSET_SCENE_HALL_LINGER_LACKEY_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_linger_lackey_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10014, "name": "PAL_ASSET_SCENE_HALL_LINGER_FOOD_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_linger_food_hub_big.p2", "width": hall_pan["width"], "height": hall_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10015, "name": "PAL_ASSET_SCENE_HALL_REWARD_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_reward_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10016, "name": "PAL_ASSET_SCENE_HALL_TASK_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_task_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10017, "name": "PAL_ASSET_SCENE_HALL_SERVE_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_serve_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10018, "name": "PAL_ASSET_SCENE_HALL_DRUNK_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_drunk_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10019, "name": "PAL_ASSET_SCENE_HALL_SHRIMP_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_shrimp_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10020, "name": "PAL_ASSET_SCENE_HALL_LINGER_LEADER_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_linger_leader_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10021, "name": "PAL_ASSET_SCENE_HALL_LINGER_LACKEY_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_linger_lackey_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10022, "name": "PAL_ASSET_SCENE_HALL_LINGER_FOOD_WEST_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "hall_linger_food_west_hub_big.p2", "width": hall_west_pan["width"], "height": hall_west_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 10023, "name": "PAL_ASSET_SCENE_OUTSIDE_PAN", "type": ASSET_TYPE_SCENE_PAN, "filename": "outside_hub_big.p2", "width": outside_pan["width"], "height": outside_pan["height"], "flags": ASSET_FLAG_P2},
        {"id": 15001, "name": "PAL_ASSET_WALK_ROOM_INTRO", "type": ASSET_TYPE_WALK_MASK, "filename": "room_intro_walk_mask.bin", "width": room_intro_mask["width"], "height": room_intro_mask["height"], "flags": ASSET_FLAG_BIN},
        {"id": 15002, "name": "PAL_ASSET_WALK_ROOM_NUDGE", "type": ASSET_TYPE_WALK_MASK, "filename": "room_nudge_walk_mask.bin", "width": room_nudge_mask["width"], "height": room_nudge_mask["height"], "flags": ASSET_FLAG_BIN},
        {"id": 15003, "name": "PAL_ASSET_WALK_STORAGE", "type": ASSET_TYPE_WALK_MASK, "filename": "storage_room_walk_mask.bin", "width": storage_room_mask["width"], "height": storage_room_mask["height"], "flags": ASSET_FLAG_BIN},
        {"id": 15004, "name": "PAL_ASSET_WALK_AUNT", "type": ASSET_TYPE_WALK_MASK, "filename": "aunt_room_walk_mask.bin", "width": aunt_room_mask["width"], "height": aunt_room_mask["height"], "flags": ASSET_FLAG_BIN},
        {"id": 15005, "name": "PAL_ASSET_WALK_CORRIDOR_LEFT", "type": ASSET_TYPE_WALK_MASK, "filename": "corridor_room_left_walk_mask.bin", "width": corridor_room_left_mask["width"], "height": corridor_room_left_mask["height"], "flags": ASSET_FLAG_BIN},
        {"id": 15006, "name": "PAL_ASSET_WALK_HALL", "type": ASSET_TYPE_WALK_MASK, "filename": "hall_walk_mask.bin", "width": hall_mask["width"], "height": hall_mask["height"], "flags": ASSET_FLAG_BIN},
        {"id": 15007, "name": "PAL_ASSET_WALK_HALL_WEST", "type": ASSET_TYPE_WALK_MASK, "filename": "hall_west_walk_mask.bin", "width": hall_west_mask["width"], "height": hall_west_mask["height"], "flags": ASSET_FLAG_BIN},
        {"id": 15008, "name": "PAL_ASSET_WALK_OUTSIDE", "type": ASSET_TYPE_WALK_MASK, "filename": "outside_walk_mask.bin", "width": outside_mask["width"], "height": outside_mask["height"], "flags": ASSET_FLAG_BIN},
    ]))
    asset_packages.append(write_asset_package("PALSPR.IDX", "PALSPR.DAT", [
        {"id": 20001, "name": "PAL_ASSET_SPRITE_STORY_ACTOR", "type": ASSET_TYPE_SPRITE, "filename": "story_actor.p4", "width": STORY_ACTOR_W, "height": STORY_ACTOR_H, "flags": ASSET_FLAG_P4},
        {"id": 20002, "name": "PAL_ASSET_SPRITE_STORY_ACTOR_MASK", "type": ASSET_TYPE_SPRITE, "filename": "story_actor_mask.p4", "width": STORY_ACTOR_W, "height": STORY_ACTOR_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 20003, "name": "PAL_ASSET_SPRITE_STORY_ACTOR_193", "type": ASSET_TYPE_SPRITE, "filename": "story_actor_193.p4", "width": STORY_ACTOR_W, "height": STORY_ACTOR_H, "flags": ASSET_FLAG_P4},
        {"id": 20004, "name": "PAL_ASSET_SPRITE_STORY_ACTOR_193_MASK", "type": ASSET_TYPE_SPRITE, "filename": "story_actor_193_mask.p4", "width": STORY_ACTOR_W, "height": STORY_ACTOR_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 20005, "name": "PAL_ASSET_SPRITE_STORY_ACTOR_627", "type": ASSET_TYPE_SPRITE, "filename": "story_actor_627.p4", "width": STORY_ACTOR_W, "height": STORY_ACTOR_H, "flags": ASSET_FLAG_P4},
        {"id": 20006, "name": "PAL_ASSET_SPRITE_STORY_ACTOR_627_MASK", "type": ASSET_TYPE_SPRITE, "filename": "story_actor_627_mask.p4", "width": STORY_ACTOR_W, "height": STORY_ACTOR_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 20007, "name": "PAL_ASSET_SPRITE_INN_NPC", "type": ASSET_TYPE_SPRITE, "filename": "inn_npc.p4", "width": INN_NPC_W, "height": INN_NPC_H, "flags": ASSET_FLAG_P4},
        {"id": 20008, "name": "PAL_ASSET_SPRITE_INN_NPC_MASK", "type": ASSET_TYPE_SPRITE, "filename": "inn_npc_mask.p4", "width": INN_NPC_W, "height": INN_NPC_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 20009, "name": "PAL_ASSET_SPRITE_TITLE", "type": ASSET_TYPE_SPRITE, "filename": "title.p4", "width": TITLE_DST_W, "height": TITLE_DST_H, "flags": ASSET_FLAG_P4},
        {"id": 20010, "name": "PAL_ASSET_SPRITE_TITLE_MASK", "type": ASSET_TYPE_SPRITE, "filename": "title_mask.p4", "width": TITLE_DST_W, "height": TITLE_DST_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 20011, "name": "PAL_ASSET_SPRITE_KITCHEN_SERVE", "type": ASSET_TYPE_SPRITE, "filename": "kitchen_serve.p4", "width": KITCHEN_SERVE_W, "height": KITCHEN_SERVE_H, "flags": ASSET_FLAG_P4},
        {"id": 20012, "name": "PAL_ASSET_SPRITE_KITCHEN_SERVE_MASK", "type": ASSET_TYPE_SPRITE, "filename": "kitchen_serve_mask.p4", "width": KITCHEN_SERVE_W, "height": KITCHEN_SERVE_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 30001, "name": "PAL_ASSET_FACE_STORY_FACES", "type": ASSET_TYPE_FACE, "filename": "story_faces.p4", "width": STORY_FACE_W, "height": STORY_FACE_H, "flags": ASSET_FLAG_P4},
        {"id": 30002, "name": "PAL_ASSET_FACE_STORY_FACES_MASK", "type": ASSET_TYPE_FACE, "filename": "story_faces_mask.p4", "width": STORY_FACE_W, "height": STORY_FACE_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 30003, "name": "PAL_ASSET_OVERLAY_INTRO", "type": ASSET_TYPE_SPRITE, "filename": "intro_overlay.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4},
        {"id": 30004, "name": "PAL_ASSET_OVERLAY_INTRO_MASK", "type": ASSET_TYPE_SPRITE, "filename": "intro_overlay_mask.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 30005, "name": "PAL_ASSET_OVERLAY_NUDGE", "type": ASSET_TYPE_SPRITE, "filename": "nudge_overlay.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4},
        {"id": 30006, "name": "PAL_ASSET_OVERLAY_NUDGE_MASK", "type": ASSET_TYPE_SPRITE, "filename": "nudge_overlay_mask.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 30007, "name": "PAL_ASSET_OVERLAY_HALL", "type": ASSET_TYPE_SPRITE, "filename": "hall_overlay.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4},
        {"id": 30008, "name": "PAL_ASSET_OVERLAY_HALL_MASK", "type": ASSET_TYPE_SPRITE, "filename": "hall_overlay_mask.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
        {"id": 30009, "name": "PAL_ASSET_OVERLAY_TASK", "type": ASSET_TYPE_SPRITE, "filename": "task_overlay.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4},
        {"id": 30010, "name": "PAL_ASSET_OVERLAY_TASK_MASK", "type": ASSET_TYPE_SPRITE, "filename": "task_overlay_mask.p4", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P4 | ASSET_FLAG_MASK},
    ]))
    asset_packages.append(write_asset_package("PALFBP.IDX", "PALFBP.DAT", [
        {"id": 31001, "name": "PAL_ASSET_FBP_LOGO", "type": ASSET_TYPE_FBP, "filename": "logo.p2", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P2},
        {"id": 31002, "name": "PAL_ASSET_FBP_DREAM", "type": ASSET_TYPE_FBP, "filename": "dream.p2", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P2},
        {"id": 31003, "name": "PAL_ASSET_FBP_STORY_SCENE", "type": ASSET_TYPE_FBP, "filename": "story_scene.p2", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P2},
        {"id": 31004, "name": "PAL_ASSET_FBP_STORY_SEQ", "type": ASSET_TYPE_FBP, "filename": "story_seq.p2", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P2},
        {"id": 31005, "name": "PAL_ASSET_FBP_SPLASH_UP", "type": ASSET_TYPE_FBP, "filename": "splash_up.p2", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P2},
        {"id": 31006, "name": "PAL_ASSET_FBP_SPLASH_DOWN", "type": ASSET_TYPE_FBP, "filename": "splash_down.p2", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P2},
        {"id": 31007, "name": "PAL_ASSET_FBP_MENU_BG", "type": ASSET_TYPE_FBP, "filename": "menu_bg.p2", "width": SCREEN_W, "height": SCREEN_H, "flags": ASSET_FLAG_P2},
    ]))
    msg_assets = []
    msg_assets.extend(build_dialog_page_assets("INTRO", 32000, story_pages))
    msg_assets.extend(build_dialog_page_assets("NUDGE", 32100, nudge_pages))
    msg_assets.extend(build_dialog_page_assets("HALL", 32200, hall_pages))
    msg_assets.extend(build_dialog_page_assets("TASK", 32300, task_pages))
    msg_assets.extend(build_dialog_page_assets("SERVE", 32400, serve_pages))
    msg_assets.extend(build_dialog_page_assets("DRUNK", 32500, drunk_pages))
    msg_assets.extend(build_dialog_page_assets("SHRIMP", 32600, shrimp_pages))
    msg_assets.extend(build_dialog_page_assets("LINGER", 32700, linger_pages))
    msg_assets.extend(build_dialog_page_assets("GRLEFT", 32730, [{
        "top": 1,
        "face": 59,
        "speaker": "苗人：",
        "lines": ["呵～累了，想早点休息"],
        "frame_idx": 0,
    }]))
    msg_assets.extend(build_dialog_page_assets("GRRIGHTA", 32740, [{
        "top": 1,
        "face": 60,
        "speaker": "苗人随从甲：",
        "lines": ["呵．．累了，想早点睡"],
        "frame_idx": 0,
    }]))
    msg_assets.extend(build_dialog_page_assets("GRRIGHTB", 32750, [{
        "top": 1,
        "face": 60,
        "speaker": "苗人随从乙：",
        "lines": ["喂！店小二，大爷们饿了", "快点把酒菜送上来"],
        "frame_idx": 0,
    }]))
    msg_assets.extend(build_dialog_page_assets("KITCHA", 32760, [{
        "top": 1,
        "face": 55,
        "speaker": "李大娘：",
        "lines": ["门口那个乞丐赶走了没有？"],
        "frame_idx": 0,
    }]))
    msg_assets.extend(build_dialog_page_assets("KITCHB", 32770, [{
        "top": 1,
        "face": 55,
        "speaker": "李大娘：",
        "lines": ["逍遥！快把桌上的酒菜端上楼去！"],
        "frame_idx": 0,
    }]))
    asset_packages.append(write_asset_package("PALMSG.IDX", "PALMSG.DAT", msg_assets))
    scr_assets = [
        {"id": 29001, "name": "PAL_ASSET_SCR_SC1_PRELUDE", "type": ASSET_TYPE_SCRIPT, "filename": "sc1_prelude.scr", "width": len(scene1_enter_prelude), "height": 0, "flags": 0, "data": encode_script_sequence_blob(scene1_enter_prelude)},
        {"id": 29002, "name": "PAL_ASSET_SCR_SC1_DIALOG0", "type": ASSET_TYPE_SCRIPT, "filename": "sc1_dialog0.scr", "width": len(scene1_enter_dialog0), "height": 0, "flags": 0, "data": encode_script_sequence_blob(scene1_enter_dialog0)},
        {"id": 29003, "name": "PAL_ASSET_SCR_SC1_STAGE0", "type": ASSET_TYPE_SCRIPT, "filename": "sc1_stage0.scr", "width": len(scene1_enter_stage0), "height": 0, "flags": 0, "data": encode_script_sequence_blob(scene1_enter_stage0)},
        {"id": 29004, "name": "PAL_ASSET_SCR_SC1_STAGE1", "type": ASSET_TYPE_SCRIPT, "filename": "sc1_stage1.scr", "width": len(scene1_enter_stage1), "height": 0, "flags": 0, "data": encode_script_sequence_blob(scene1_enter_stage1)},
        {"id": 29005, "name": "PAL_ASSET_SCR_SC1_STAGE2", "type": ASSET_TYPE_SCRIPT, "filename": "sc1_stage2.scr", "width": len(scene1_enter_stage2), "height": 0, "flags": 0, "data": encode_script_sequence_blob(scene1_enter_stage2)},
        {"id": 29006, "name": "PAL_ASSET_SCR_SC4_PRELUDE", "type": ASSET_TYPE_SCRIPT, "filename": "sc4_prelude.scr", "width": len(scene4_enter_prelude), "height": 0, "flags": 0, "data": encode_script_sequence_blob(scene4_enter_prelude)},
    ]
    for row in autoscript_objects:
        scr_assets.append({
            "id": 29100 + row["object_id"],
            "name": f"PAL_ASSET_SCR_AUTO_OBJ{row['object_id']}",
            "type": ASSET_TYPE_SCRIPT,
            "filename": f"auto_{row['object_id']}.scr",
            "width": len(row["instructions"]),
            "height": row["auto_entry"],
            "flags": 0,
            "data": encode_script_sequence_blob(row["instructions"]),
        })
    asset_packages.append(write_asset_package("PALSCR.IDX", "PALSCR.DAT", scr_assets))
    write_asset_ids_inc(asset_packages)
    write_asset_report(asset_packages)


if __name__ == "__main__":
    main()
