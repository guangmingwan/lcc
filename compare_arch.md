# Lvm-linux vs Lc-linux 架构对比

## Lvm-linux (正确工作)
- **双栈架构**：
  - `eval_stack + eval_top`: 表达式求值栈，所有值压入这里
  - `lRam + local_bp/local_sp`: 局部变量栈
- **参数传递**：
  - 函数参数压入 eval_stack
  - add_bp 从 eval_stack 复制参数到 lRam[local_bp+5...]
  - 系统调用参数从 eval_stack 获取 (get_val())
- **局部变量访问**：
  - LVINT 从 lRam[local_bp + offset] 读取

## Lc-linux (当前实现)
- **单栈架构**：
  - `stack + sp`: 所有值都在这个栈上
  - `local_vars[]`: 独立的局部变量数组
- **参数传递**：
  - 函数参数压入 stack
  - TK_ADDBP 应该从 stack 复制参数到 local_vars
  - 系统调用参数从 stack 弹出 (stack_pop)
- **局部变量访问**：
  - LVINT 从 local_vars[offset] 读取

## 问题
Lc-linux 尝试模仿 Lvm-linux 的行为，但使用单栈架构导致参数传递问题。
需要重构以匹配 Lvm-linux 的双栈架构，或修复当前单栈实现中的参数传递。
