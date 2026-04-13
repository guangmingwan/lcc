# VSCode LavaX Native 调试配置

## 📦 已创建的文件

| 文件 | 说明 |
|------|------|
| `.vscode/launch.json` | 调试配置（2 个 LavaX Native 配置） |
| `.vscode/tasks.json` | 编译任务（3 个任务） |
| `.vscode/c_cpp_properties.json` | C/C++ IntelliSense 配置 |
| `.vscode/settings.json` | VSCode 工作区设置 |

## 🚀 使用方法

### 快速调试 test_hello_simple.c（推荐）

1. 按 `Ctrl+Shift+D` 打开调试面板
2. 选择：`🔥 LavaX Native 调试 test_hello_simple.c`
3. 按 `F5` 启动
4. 自动编译并断在 main 函数

### 调试其他测试文件

1. 修改 `tasks.json` 中的编译命令
2. 或手动编译后使用 GDB：
   ```bash
   ./lc test/你的文件.c -native -o /tmp/test_native -g
   gdb /tmp/test_native
   ```

## 🔧 已修复的问题

### 问题 1：Makefile Tools 错误
- ✅ 已简化配置，不依赖 Makefile Tools
- ✅ 使用直接的 shell 命令编译

### 问题 2：C/C++ 扩展配置警告
- ✅ 已创建 `c_cpp_properties.json`
- ✅ 关闭错误波浪线 (`errorSquiggles: disabled`)
- ✅ 设置正确的包含路径

### 问题 3：调试器类型
- ✅ 使用 `cppdbg`（C/C++ 扩展提供，最稳定）
- ✅ 需要安装 C/C++ 扩展 (`ms-vscode.cpptools`)

## ⚠️ 前提条件

确保已安装：
1. **C/C++ 扩展**：`ms-vscode.cpptools`
2. **GDB**：`sudo apt install gdb`
3. **编译器**：`./lc` 已编译

## 📝 可用配置

| 配置名称 | 输出文件 | 用途 |
|---------|---------|------|
| 🔥 LavaX Native GDB 源码级调试 | `/tmp/lavax_native_test` | 调试 test_hello.c |
| 🔥 LavaX Native 调试 test_hello_simple.c | `/tmp/test_hello_simple_native` | 简单测试（推荐） |

## 💡 调试技巧

- `F5` - 继续/开始调试
- `F10` - 单步跳过
- `F11` - 单步进入
- `F9` - 切换断点
- `Shift+F11` - 单步跳出

---

**现在按 `F5` 开始调试！** 🎉
