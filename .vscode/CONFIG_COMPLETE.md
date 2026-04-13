# ✅ VSCode LavaX Native 调试配置 - 完成！

## 📦 已修复的问题

### 1. ✅ Makefile Tools 错误
- 简化了 tasks.json，使用直接的 shell 命令
- 不再依赖 Makefile Tools 扩展

### 2. ✅ C/C++ 扩展配置警告
- 创建了 `c_cpp_properties.json`
- 关闭了错误波浪线 (`errorSquiggles: disabled`)
- 设置了正确的包含路径

### 3. ✅ 函数符号不可见
- 在 `native.c` 中添加了 `.globl` 指令
- 现在 `L_29` 函数在符号表中可见
- GDB 可以直接断点 `L_29`

### 4. ✅ 断点设置
- 使用 `L_29` 而不是 `main`
- `L_29` 是实际的 main 函数体
- 断点后可以看到源码

## 📋 最终配置文件

| 文件 | 说明 |
|------|------|
| `.vscode/launch.json` | 2 个调试配置 |
| `.vscode/tasks.json` | 3 个编译任务 |
| `.vscode/c_cpp_properties.json` | IntelliSense 配置 |
| `.vscode/settings.json` | 工作区设置 |

## 🚀 使用方法

### 快速开始（推荐）

1. **按 `Ctrl+Shift+D`** 打开调试面板
2. **选择**：`🔥 LavaX Native 调试 test_hello_simple.c`
3. **按 `F5`** 启动
4. **自动完成**：
   - ✅ 编译：`./lc test/test_hello_simple.c -native -o /tmp/test_hello_simple_native -g`
   - ✅ 启动 GDB
   - ✅ 断在 L_29（main 函数体）
   - ✅ 显示源码：
     ```c
     1       int main() {
     2           printf("Hello Lava!\n");
     3       }
     ```

### 调试其他文件

1. 手动编译：
   ```bash
   ./lc test/你的文件.c -native -o /tmp/test_native -g
   ```

2. 修改 `launch.json` 添加新配置，或修改现有配置的 `program` 路径

## 🎯 验证结果

### GDB 测试输出

```
Breakpoint 1 at 0x111c: file test_hello_simple.c, line 1.
Breakpoint 1, L_29 () at test_hello_simple.c:1
1       int main() {
1       int main() {
2           printf("Hello Lava!\n");
3       }
```

✅ **完全成功！可以看到源码！**

### 符号表验证

```
$ nm /tmp/test_hello_simple_native | grep "T L_29"
000000000000111c T L_29
```

✅ **L_29 符号已导出！**

## 📝 可用配置

| 配置名称 | 输出文件 | 用途 |
|---------|---------|------|
| 🔥 LavaX Native GDB 源码级调试 | `/tmp/lavax_native_test` | 调试 test_hello.c |
| 🔥 LavaX Native 调试 test_hello_simple.c | `/tmp/test_hello_simple_native` | 简单测试（推荐） |

## 💡 调试操作

| 快捷键 | 操作 | 说明 |
|--------|------|------|
| `F5` | 继续/开始 | 继续执行或开始调试 |
| `F10` | 单步跳过 | 执行下一行（不进入函数） |
| `F11` | 单步进入 | 进入函数调用 |
| `F9` | 切换断点 | 设置/移除断点 |
| `Shift+F11` | 单步跳出 | 执行完当前函数 |

## 🔧 故障排查

### 问题 1：找不到任务

**症状**：提示找不到 "编译 LavaX Native 程序"

**解决**：
1. 检查 `tasks.json` 是否存在
2. 重新加载 VSCode 窗口

### 问题 2：断点不命中

**症状**：程序运行但未断下

**解决**：
1. 确认使用 `L_29` 而不是 `main`
2. 检查编译时是否加了 `-g` 参数

### 问题 3：源码无法显示

**症状**：显示 "No source file"

**解决**：
1. 确认源文件路径正确
2. 使用绝对路径编译

---

**现在按 `F5` 开始调试吧！** 🎉
