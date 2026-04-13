# VSCode LavaX Native GDB 调试配置 - 使用指南

## 📦 已创建的文件

### 1. `.vscode/launch.json`
调试配置文件，包含以下配置：

| 配置名称 | 说明 | 适用场景 |
|---------|------|---------|
| 🔥 LavaX Native GDB 源码级调试 | 编译 test_hello.c 并调试 | 快速测试 |
| 🔥 LavaX Native 调试（选择测试文件） | 弹窗选择文件 | 测试不同用例 |
| 🔥 LavaX Native 调试 test_hello.c | 专用配置 | 频繁调试 |

### 2. `.vscode/tasks.json`
编译任务配置，包含以下任务：

| 任务名称 | 说明 | 输出 |
|---------|------|------|
| 编译 LavaX Native 程序 | 编译 test_hello.c | `/tmp/lavax_native_test` |
| 编译 LavaX Native 程序（选择文件） | 选择文件编译 | `/tmp/lavax_native_test` |
| 编译 test_hello.c (Native) | 快速编译 | `/tmp/test_hello_native` |
| 编译所有测试 (Native) | 批量编译 | `/tmp/test_*_native` |

### 3. `test/test_vscode_debug.sh`
命令行测试脚本，用于验证配置是否正确。

## 🚀 快速开始

### 方法 1：使用 VSCode 调试面板（推荐）

1. **打开 VSCode**
2. **打开调试面板** (`Ctrl+Shift+D`)
3. **选择配置**：点击下拉菜单，选择：
   - `🔥 LavaX Native GDB 源码级调试`
4. **启动调试**：按 `F5` 或点击绿色播放按钮
5. **等待编译**：终端会显示编译进度
6. **自动断点**：程序会断在 main 函数
7. **查看源码**：编辑器会显示对应的 LavaX 源码

### 方法 2：命令行测试

```bash
# 运行测试脚本
./test/test_vscode_debug.sh

# 或指定测试文件
./test/test_vscode_debug.sh test/test_printf.c
```

## 🎯 调试操作

### 断点控制

| 操作 | 快捷键 | 说明 |
|------|--------|------|
| 切换断点 | `F9` | 在当前行设置/移除断点 |
| 条件断点 | 右键断点 → 编辑断点 | 设置条件断点 |
| 函数断点 | `Ctrl+Shift+P` → `Debug: Add Function Breakpoint` | 按函数名断点 |

### 单步执行

| 操作 | 快捷键 | 说明 |
|------|--------|------|
| 继续 | `F5` | 继续执行到下一个断点 |
| 单步跳过 | `F10` | 执行下一行（不进入函数） |
| 单步进入 | `F11` | 进入函数调用 |
| 单步跳出 | `Shift+F11` | 执行完当前函数 |

### 查看信息

| 操作 | 说明 |
|------|------|
| 变量面板 | 自动显示局部变量 |
| 监视 | 添加表达式监视 |
| 调用堆栈 | 显示函数调用链 |
| 终端 | 查看程序输出 |

## 💡 调试技巧

### 1. 查看源码

断点后，编辑器会自动显示对应的 LavaX 源码：

```c
int main() {
    int a = 1;        ← 当前行
    printf("a = %d\n", a);
    ...
}
```

### 2. 查看变量

在变量面板中可以看到：
- 局部变量（`a`, `g_global` 等）
- 寄存器值

### 3. 设置条件断点

1. 右键断点 → `编辑断点`
2. 输入条件表达式：`a == 10`
3. 只有当条件满足时才会断下

### 4. 查看调用栈

在调用堆栈面板中可以看到：
```
L_36 () at test/test_hello.c:7
main () at test/test_hello.c:2
_start ()
```

## 🔧 常见问题

### Q1: 编译失败

**症状**：调试前提示编译错误

**解决**：
1. 查看终端输出
2. 确认 `./lc` 存在
3. 确认测试文件路径正确

### Q2: 断点不命中

**症状**：程序运行但未断下

**解决**：
1. 检查函数名是否正确
2. 使用 `break main` 手动设置
3. 查看调试控制台输出

### Q3: 源码无法显示

**症状**：显示 "No source file"

**解决**：
1. 确认源文件存在
2. 使用绝对路径
3. 检查 `.ldb` 文件是否生成

### Q4: 变量无法查看

**症状**：变量面板为空

**说明**：
- 当前 DWARF 信息只包含行号映射
- 变量调试信息尚未生成
- 可以使用 `print` 命令查看寄存器

## 📊 支持的测试用例

| 文件 | 说明 | 推荐度 | 状态 |
|------|------|--------|------|
| `test/test_hello.c` | Hello World | ⭐⭐⭐⭐⭐ | ✅ 完全支持 |
| `test/test_printf.c` | 多个 printf | ⭐⭐⭐⭐ | ✅ 支持 |
| `test/test_addr.c` | 地址操作 | ⭐⭐⭐ | ✅ 支持 |
| `test/test_array.c` | 数组操作 | ⭐⭐⭐⭐ | ✅ 支持 |
| `test/test_ptr.c` | 指针操作 | ⭐⭐⭐⭐ | ✅ 支持 |
| `test/test_loop.c` | 循环控制 | ⭐⭐⭐⭐ | ✅ 支持 |

## 🎓 进阶用法

### 自定义断点位置

修改 `launch.json` 中的 `setupCommands`：

```json
"setupCommands": [
    {
        "text": "-break-insert main",
        "ignoreFailures": true
    },
    {
        "text": "-break-insert lrt_init_data",
        "ignoreFailures": true
    }
]
```

### 添加新的测试文件

1. 在 `tasks.json` 中添加编译任务
2. 在 `launch.json` 中添加调试配置
3. 使用 `🔥 LavaX Native 调试（选择测试文件）` 快速测试

### 批量编译

使用任务 `编译所有测试 (Native)` 批量编译所有测试文件。

## 📝 配置文件示例

### 添加 test_printf.c 调试

**launch.json**:
```json
{
    "name": "🔥 LavaX Native 调试 test_printf.c",
    "type": "cppdbg",
    "request": "launch",
    "program": "/tmp/test_printf_native",
    "args": [],
    "cwd": "${workspaceFolder}",
    "preLaunchTask": "编译 test_printf.c (Native)",
    "MIMode": "gdb",
    "setupCommands": [
        {
            "text": "-break-insert main",
            "ignoreFailures": true
        }
    ]
}
```

**tasks.json**:
```json
{
    "label": "编译 test_printf.c (Native)",
    "type": "shell",
    "command": "./lc",
    "args": [
        "${workspaceFolder}/test/test_printf.c",
        "-native",
        "-o",
        "/tmp/test_printf_native",
        "-g"
    ]
}
```

---

**享受 LavaX Native GDB 源码级调试！** 🎉

如有问题，请查看：
- `docs/GDB_源码级调试成功报告.md`
- `docs/GDB_调试联调指南.md`
