# VSCode LavaX Native GDB 源码级调试配置

## 📋 配置文件说明

### launch.json - 调试配置

提供以下调试配置：

#### 🔥 推荐使用的配置

1. **🔥 LavaX Native GDB 源码级调试**
   - 编译 `test/test_hello.c` 为原生程序
   - 自动断点在 `L_29`（main 函数）
   - 输出到 `/tmp/lavax_native_test`

2. **🔥 LavaX Native 调试（选择测试文件）**
   - 弹窗选择要编译的测试文件
   - 自动断点在 `L_29`
   - 适合测试不同用例

3. **🔥 LavaX Native 调试 test_hello.c**
   - 快速调试 test_hello.c
   - 输出到 `/tmp/test_hello_native`

### tasks.json - 编译任务

提供以下编译任务：

1. **编译 LavaX Native 程序**
   - 编译 `test/test_hello.c`
   - 命令：`./lc test/test_hello.c -native -o /tmp/lavax_native_test -g`

2. **编译 LavaX Native 程序（选择文件）**
   - 弹窗选择文件
   - 命令：`./lc <选择的文件> -native -o /tmp/lavax_native_test -g`

3. **编译 test_hello.c (Native)**
   - 快速编译 test_hello.c
   - 命令：`./lc test/test_hello.c -native -o /tmp/test_hello_native -g`

4. **编译所有测试 (Native)**
   - 批量编译所有 test_*.c 文件
   - 输出到 `/tmp/<文件名>_native`

## 🚀 使用方法

### 方法 1：快速调试 test_hello.c

1. 按 `F5` 或点击调试面板
2. 选择 **🔥 LavaX Native GDB 源码级调试**
3. 等待编译完成
4. 自动断点在 main 函数
5. 查看源码、单步执行、查看变量

### 方法 2：选择测试文件

1. 按 `F5`
2. 选择 **🔥 LavaX Native 调试（选择测试文件）**
3. 输入测试文件路径（如：`test/test_printf.c`）
4. 等待编译
5. 开始调试

### 方法 3：手动编译后调试

1. `Ctrl+Shift+P` → `Tasks: Run Task`
2. 选择 **编译 LavaX Native 程序**
3. 切换到调试面板
4. 选择 **🔥 LavaX Native GDB 源码级调试**
5. 开始调试

## 🎯 调试技巧

### 断点设置

```gdb
# 在 main 函数断点（自动）
break L_29

# 在特定行断点
break *0x1127

# 在运行时函数断点
break lrt_init_data
break lrt_stack_printf
break printf@plt
```

### 单步执行

| 快捷键 | 命令 | 说明 |
|--------|------|------|
| `F10` | `next` | 下一行（跳过函数调用） |
| `F11` | `step` | 单步进入函数 |
| `Shift+F11` | `finish` | 执行完当前函数 |
| `F5` | `continue` | 继续执行到下一个断点 |

### 查看信息

| 命令 | 说明 |
|------|------|
| `list` | 显示源码 |
| `info locals` | 查看局部变量 |
| `info registers` | 查看寄存器 |
| `disassemble` | 查看反汇编 |
| `bt` | 查看调用栈 |

## 📊 测试用例列表

| 文件 | 说明 | 推荐度 |
|------|------|--------|
| `test/test_hello.c` | Hello World | ⭐⭐⭐⭐⭐ |
| `test/test_printf.c` | 多个 printf | ⭐⭐⭐⭐ |
| `test/test_addr.c` | 地址操作 | ⭐⭐⭐ |
| `test/test_array.c` | 数组操作 | ⭐⭐⭐⭐ |
| `test/test_ptr.c` | 指针操作 | ⭐⭐⭐⭐ |
| `test/test_loop.c` | 循环控制 | ⭐⭐⭐⭐ |

## 🔧 故障排查

### 问题 1：编译失败

**症状**：调试前提示编译错误

**解决**：
1. 查看终端输出
2. 确认 `./lc` 编译器存在
3. 确认测试文件存在

### 问题 2：断点不命中

**症状**：程序运行但未断在 main

**解决**：
1. 检查函数名是否为 `L_29`
2. 使用 `info functions` 查看所有函数
3. 手动设置断点：`break main`

### 问题 3：源码无法显示

**症状**：显示 "No source file" 警告

**解决**：
1. 确认源文件路径正确
2. 使用绝对路径编译
3. 检查 `.ldb` 文件是否生成

## 📝 配置示例

### 添加新的测试文件

在 `launch.json` 中添加：

```json
{
    "name": "🔥 LavaX Native 调试 test_xxx.c",
    "type": "cppdbg",
    "request": "launch",
    "program": "/tmp/test_xxx_native",
    "args": [],
    "cwd": "${workspaceFolder}",
    "preLaunchTask": "编译 test_xxx.c (Native)",
    "MIMode": "gdb",
    "setupCommands": [
        {
            "text": "-break-insert L_29",
            "ignoreFailures": true
        }
    ]
}
```

在 `tasks.json` 中添加：

```json
{
    "label": "编译 test_xxx.c (Native)",
    "type": "shell",
    "command": "./lc",
    "args": [
        "${workspaceFolder}/test/test_xxx.c",
        "-native",
        "-o",
        "/tmp/test_xxx_native",
        "-g"
    ]
}
```

## 🎓 进阶配置

### 自定义断点位置

修改 `setupCommands` 中的断点设置：

```json
"setupCommands": [
    {
        "text": "-break-insert L_29",      // main 函数
        "ignoreFailures": true
    },
    {
        "text": "-break-insert lrt_init_data",  // 运行时初始化
        "ignoreFailures": true
    }
]
```

### 启用调试日志

修改 `logging` 配置：

```json
"logging": {
    "engineLogging": true,    // GDB 引擎日志
    "trace": true             // 跟踪信息
}
```

### 使用外部终端

修改为外部控制台：

```json
"externalConsole": true
```

---

**享受 LavaX Native GDB 源码级调试！** 🎉
