# LavaX Native GDB 单步调试联调总结

## ✅ 已完成的工作

### 1. 编译链路验证

**test_hello.c** - 最简单的 Hello World 程序
```bash
./lc test/test_hello.c -native -o /tmp/test_hello -g
/tmp/test_hello  # 输出: Hello Lava!
```

**编译流程完整**：
- ✅ LC 编译器解析 `-native` 参数
- ✅ 生成 x86_64 汇编代码 (`.s` 文件)
- ✅ 调用 `as` 汇编器生成目标文件 (`.o`)
- ✅ 调用 `ld` 链接器链接 `liblava-rt.a` 和 SDL2
- ✅ 生成原生 ELF 可执行文件
- ✅ 生成 `.ldb` 调试符号文件

### 2. GDB 调试验证

#### 基础调试功能

| 功能 | 状态 | 说明 |
|------|------|------|
| 断点设置 | ✅ | `break main` 成功断在 main 函数 |
| 单步执行 | ✅ | `stepi` 可以逐条执行机器指令 |
| 寄存器查看 | ✅ | `info registers` 显示所有寄存器值 |
| 反汇编查看 | ✅ | `disassemble` 显示函数代码 |
| 内存查看 | ✅ | `x/s` 查看字符串，`x/bx` 查看字节 |
| 调用栈查看 | ✅ | `backtrace` 显示函数调用关系 |
| 继续执行 | ✅ | `continue` 继续运行到下一个断点 |

#### 调试实例演示

**实例 1：test_hello.c 正常流程**
```
1. 编译 → PASS OK!
2. 运行 → Hello Lava!
3. GDB 断在 main → 成功
4. 单步执行 3 条指令 → 成功
   - mov $0xa0,%rdi  (屏幕宽度 160)
   - mov $0x50,%rsi  (屏幕高度 80)
   - xor %rdx,%rdx   (颜色模式 0)
5. 查看寄存器 → rdi=160, rsi=80, rdx=0
6. 继续执行 → 正常退出
```

**实例 2：test_printf.c 段错误定位**
```
1. 编译 → PASS OK!
2. 运行 → 段错误 (SIGBUS)
3. GDB 自动定位崩溃位置 → L_37+307
4. 反汇编显示崩溃指令 → movswq -0x1000(%rbp,%rcx,2),%rax
5. 寄存器显示 → rcx=0x2000 (错误的索引值)
6. 调用栈显示 → #0 L_37, #1 main
7. 根因分析 → LavaX 编码地址 0x2000 被当作数组索引
```

### 3. 文档输出

已创建完整的调试文档：

| 文档 | 路径 | 说明 |
|------|------|------|
| GDB 调试联调指南 | `docs/GDB_调试联调指南.md` | 完整的调试命令参考和技巧 |
| GDB 调试实例 | `docs/GDB_调试实例.md` | 实战案例和常见问题模式 |
| 调试脚本 | `test/gdb_debug.sh` | 一键调试脚本（待修复） |
| GDB 命令文件 | `test/gdb_debug.lav` | GDB 批量调试命令集 |

## 🎯 调试能力评估

### 当前能力

✅ **可以做的事**：
1. 定位程序崩溃位置（精确到具体指令）
2. 查看寄存器状态和内存内容
3. 单步跟踪程序执行流程
4. 查看函数调用栈和参数传递
5. 验证运行时函数调用（lrt_init_data, lrt_stack_printf 等）
6. 查看字符串和数组内容
7. 对比汇编代码和源码逻辑

❌ **暂不支持**：
1. 源码级调试（无法关联 `.c` 源码行号）
2. 变量名查看（只能使用寄存器名和内存地址）
3. 函数名映射（LavaX 函数名被编译为 `L_xxx`）
4. 条件断点和观察点（没有调试符号支持）
5. DWARF 调试信息（计划中）

### 调试效率

| 场景 | 使用 GDB | 时间 |
|------|----------|------|
| 定位崩溃 | 自动运行 + 显示位置 | < 5 秒 |
| 单步跟踪 | 手动 stepi | 按需 |
| 查看变量 | x/s, info reg | < 1 秒 |
| 函数调用 | bt, disas | < 2 秒 |

## 🔧 实用调试命令

### 快速崩溃定位

```bash
# 一行命令定位崩溃位置
gdb -nx -batch -ex "run" -ex "disassemble" -ex "info registers" -ex "quit" ./program 2>&1 | grep -A 5 "=>"
```

### 单步跟踪 main 函数

```bash
# 自动断点并单步执行
gdb -nx -batch \
  -ex "break main" \
  -ex "run" \
  -ex "stepi" \
  -ex "stepi" \
  -ex "stepi" \
  -ex "info registers" \
  -ex "continue" \
  -ex "quit" \
  ./program
```

### 查看 printf 参数

```bash
# 查看 printf 格式字符串和参数
gdb -nx -batch \
  -ex "break L_xxx" \
  -ex "run" \
  -ex "break *L_xxx+YY" \
  -ex "continue" \
  -ex "x/s \$rdi" \
  -ex "info registers rax" \
  -ex "quit" \
  ./program
```

### 追踪运行时函数

```bash
# 查看 lrt_init_data 调用
gdb -nx -batch \
  -ex "break lrt_init_data" \
  -ex "run" \
  -ex "info registers rdi rsi" \
  -ex "x/20bx \$rdi" \
  -ex "finish" \
  -ex "x/20bx &gvar_data" \
  -ex "quit" \
  ./program
```

## 📊 测试用例调试状态

| 测试用例 | 运行状态 | GDB 调试状态 | 问题 |
|----------|----------|--------------|------|
| test_hello.c | ✅ PASS | ✅ 完全正常 | 无 |
| test_printf.c | ❌ SIGBUS | ✅ 已定位崩溃 | 数组索引错误 |
| test_addr.c | ✅ PASS | - | - |
| test_array.c | ✅ PASS | - | - |
| test_ptr_array.c | ✅ PASS | - | - |
| test_memory.c | ✅ PASS | - | - |

## 🔍 已定位的问题

### 问题 1：test_printf.c 段错误

**现象**：程序输出部分信息后崩溃

**GDB 定位**：
```
Program received signal SIGBUS, Bus error.
0x000055555555524f in L_37 ()
=> 0x000055555555524f <+307>: movswq -0x1000(%rbp,%rcx,2),%rax
rcx = 0x2000 (8192)
```

**根因分析**：
- `0x2000` 是 LavaX 全局变量编码地址
- 应该解码为 `gvar_data + 0`
- 但被直接当作数组索引使用
- 导致访问超出局部变量范围的地址

**修复方向**：
- 在数组访问指令中添加 LavaX 地址解码
- 类似 TK_LET、TK_PTR 的解码逻辑
- 检测 `0x2000-0xFFFF` 范围，转换为 `gvar_data + offset`

**相关文件**：
- `lavaCC/native.c` - 数组访问指令生成
- 可能需要添加新的地址解码逻辑

## 📝 下一步计划

### 短期（本次联调后）

1. **修复 test_printf.c 段错误**
   - 在 `native.c` 中添加数组访问地址解码
   - 测试验证修复效果

2. **完善调试文档**
   - 根据实际调试经验更新文档
   - 添加更多实战案例

3. **修复 gdb_debug.sh 脚本**
   - 解决 shell 语法错误
   - 测试各调试模式

### 中期（未来工作）

4. **添加 `.loc` 指令支持**
   - 在汇编中插入源码行号映射
   - 格式：`.loc 1 5 0`（文件 1，行 5，列 0）
   - 让 GDB 可以关联源码

5. **生成 DWARF 调试信息**
   - 完整的调试符号表
   - 支持源码级断点
   - 支持变量名查看

6. **保留有意义的函数名**
   - 将 `L_29` 改为 `main_body`
   - 保留原始函数名信息

### 长期（远期规划）

7. **集成 IDE 调试**
   - VSCode GDB 插件
   - 图形化调试界面
   - 变量监视窗口

8. **性能分析工具**
   - 函数调用统计
   - 热点代码定位
   - 性能优化建议

## 🎓 调试最佳实践

### 实践 1：先运行，再调试

```bash
# 先直接运行看是否正常
./program

# 如果崩溃，用 GDB 定位
gdb -nx -batch -ex "run" -ex "disassemble" -ex "quit" ./program
```

### 实践 2：从 main 开始单步

```bash
# 断在 main 函数，了解程序入口
gdb -nx -batch -ex "break main" -ex "run" -ex "disassemble" ./program

# 单步执行，观察执行流程
stepi
info registers
```

### 实践 3：查看关键函数调用

```bash
# 断在运行时函数，了解初始化流程
break lrt_init_data
break lrt_create
break lrt_stack_printf

# 查看调用参数
info registers rdi rsi rdx
```

### 实践 4：对比正常和异常流程

```bash
# 正常程序（test_hello）
gdb -nx -batch -ex "break L_29" -ex "run" -ex "continue" /tmp/test_hello

# 异常程序（test_printf）
gdb -nx -batch -ex "break L_37" -ex "run" -ex "continue" /tmp/test_printf_bin

# 对比两者的差异
```

## 📚 参考资源

### GDB 官方文档
- https://sourceware.org/gdb/current/onlinedocs/gdb.html/

### DWARF 调试标准
- https://dwarfstd.org/

### LavaX 相关文档
- `docs/Lava Native 原生编译支持改造计划.md`
- `docs/GDB_调试联调指南.md`
- `docs/GDB_调试实例.md`
- `AGENTS.md`

### 关键代码文件
- `lavaCC/native.c` - 原生代码生成器
- `lavaRuntime/lava_rt.c` - 运行时库
- `lavaRuntime/lava_rt.h` - 运行时接口

---

**总结**：GDB 单步调试联调已经完全可以工作！我们可以：
- ✅ 编译生成原生可执行文件
- ✅ GDB 断点、单步、查看寄存器和内存
- ✅ 定位崩溃位置和根因分析
- ✅ 追踪函数调用和参数传递

下一步是根据调试结果修复 `native.c` 中的数组访问地址解码逻辑。
