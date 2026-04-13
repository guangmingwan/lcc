# LavaX Native GDB 源码级调试 - 实现报告

## 📊 当前状态

### ✅ 已完成的工作

1. **调试符号系统导出**
   - ✅ 修改 `debug.c` 和 `debug.h`，导出调试符号表
   - ✅ `native.c` 可以访问 `ldb_lines[]`、`ldb_funcs[]`、`ldb_files[]`
   - ✅ 字节码地址 → 源码行号映射完整

2. **汇编代码插入 `.loc` 指令**
   - ✅ 在 `bc_to_asm()` 中生成 `.file` 指令
   - ✅ 为函数定义生成 `.loc 1 <line> 1` 指令
   - ✅ 为字节码指令生成 `.loc` 行号映射
   - ✅ 示例输出：
     ```assembly
     .file 1 "test/test_hello.c"
     ...
     .loc 1 1 1  # 函数定义
     L_29:
         pushq %rbp
         ...
     .loc 1 2 1
         pushq $0
     ```

3. **汇编器调用优化**
   - ✅ 调试模式下使用 `gcc -c -x assembler-with-cpp` 汇编
   - ✅ 非调试模式使用 `as` 直接汇编
   - ✅ 尝试 `as --gdwarf2` 参数

### ❌ 当前限制

**GDB 无法识别源码的原因：**

1. **DWARF 格式不完整**
   - `.loc` 指令需要配合完整的 `.debug_line` 段
   - GCC/AS 生成的 DWARF5 格式与我们插入的 `.loc` 不兼容
   - GDB 报告：`warning: 1 ./elf/<built-in>: 没有那个文件或目录`

2. **路径问题**
   - `.file` 使用相对路径 `"test/test_hello.c"`
   - GDB 期望绝对路径或编译时的工作目录

3. **缺少 DWARF 段**
   - 没有 `.debug_info`、`.debug_abbrev`、`.debug_line` 等段
   - GDB 无法建立完整的符号表

## 🔍 技术尝试记录

### 尝试 1：使用 `.loc` 指令 + `as --gdwarf2`

**命令**：
```bash
as --gdwarf2 -o test.o test.s
```

**结果**：❌ 失败
- GDB 仍然无法识别源码
- `.loc` 指令被忽略或解析错误

### 尝试 2：使用 GCC 汇编器

**命令**：
```bash
gcc -c -x assembler-with-cpp -o test.o test.s
```

**结果**：❌ 失败
- GCC 对 `.loc` 指令的处理与 GDB 期望不符
- GDB 报告 `./elf/<built-in>` 错误

### 尝试 3：修改 `.file` 格式

**尝试格式**：
```assembly
.file 1 "test/test_hello.c"                    # 简单路径
.file 0 "/home/netwan/proj" "test_hello.c"    # DWARF2 格式
```

**结果**：❌ 失败
- 两种格式都无法被 GDB 正确识别

### 尝试 4：参考 GCC 输出

**GCC 生成的汇编**：
```assembly
.file   "test_gcc.c"
.file 0 "/home/netwan/myprojects/Lc-linux" "/tmp/test_gcc.c"
...
.loc 1 2 12
.cfi_startproc
...
```

**关键差异**：
- GCC 生成完整的 `.debug_*` 段
- 使用 `.Ltext0`、`.Letext0` 标记文本段边界
- 包含 `.cfi_*` 调用帧信息

## 💡 可行方案

### 方案 A：生成完整 DWARF 调试信息（推荐长期方案）

**工作量**：3-5 天

**步骤**：
1. 在 `native.c` 中生成 `.debug_line` 段
2. 生成 `.debug_info`、`.debug_abbrev`、`.debug_str` 段
3. 使用 ELF 库（如 libelf）直接写入 DWARF 段
4. 或生成中间 `.s` 文件，让 GCC 处理

**优点**：
- 完整的 GDB 源码级调试支持
- 支持断点、变量查看、调用栈
- 标准兼容

**缺点**：
- 实现复杂
- 需要深入理解 DWARF 格式

### 方案 B：使用 `.ldb` 文件 + GDB 脚本（推荐短期方案）✅

**工作量**：1-2 天

**步骤**：
1. 保留现有 `.ldb` 文件生成
2. 编写 GDB Python 脚本加载 `.ldb` 文件
3. 提供地址 → 行号映射查询命令
4. 用户手动使用 `list *addr` 查看源码

**优点**：
- 实现简单
- 立即可用
- 保留现有调试符号系统

**缺点**：
- 不是全自动的源码级调试
- 需要额外步骤

**实现示例**：
```gdb
(gdb) source test/load_ldb.py
(gdb) load-ldb /tmp/test_hello.ldb
(gdb) info line *0x555555555120
# 输出: Line 1 of "test/test_hello.c" starts at address 0x55555555511c <L_29>
```

### 方案 C：在汇编中插入源码注释（最简单）

**工作量**：半天

**步骤**：
1. 在生成的 `.s` 文件中插入源码行注释
2. 格式：`# line 1 "test/test_hello.c"`
3. GDB 可能识别并显示

**示例**：
```assembly
# 1 "test/test_hello.c"
L_29:
    pushq %rbp
    # 2 "test/test_hello.c"
    pushq $0
    leaq .L_str_0(%rip), %rax
```

**优点**：
- 最简单
- 无需修改调试符号系统

**缺点**：
- GDB 支持不确定
- 可能不起作用

## 📋 下一步行动计划

### 立即可以做的（今天）

✅ **已完成**：
1. 导出调试符号表
2. 生成 `.loc` 指令
3. 调试汇编器调用

🔄 **下一步**：
1. **测试方案 C**：在汇编中插入 `# line` 注释
2. **完善 GDB 脚本**：完成 `load_ldb.py` 功能
3. **编写使用文档**：说明如何用 `.ldb` 文件调试

### 本周可以做的

4. **实现方案 A 的基础版**：
   - 生成 `.debug_line` 段（使用 libelf 或手动）
   - 至少支持行号映射
   - 测试 GDB `list` 命令

5. **集成到编译流程**：
   - `-native -g` 自动生成完整 DWARF
   - 文档更新

### 长期优化

6. **完整 DWARF5 支持**
7. **变量名映射**
8. **IDE 集成**

## 🛠️ 当前可用的调试方法

### 方法 1：使用 GDB 查看汇编 + 手动对照 `.ldb`

```bash
# 1. 编译
./lc test/test_hello.c -native -o /tmp/test -g

# 2. GDB 调试
gdb /tmp/test
(gdb) break L_29
(gdb) run
(gdb) disassemble
(gdb) x/i $pc
```

**查看 `.ldb` 文件映射**：
```bash
# Python 脚本解析 .ldb
python3 << 'EOF'
import struct

with open('/tmp/test_hello.ldb', 'rb') as f:
    magic = f.read(4)
    file_count = struct.unpack('i', f.read(4))[0]
    
    print(f"文件数: {file_count}")
    for i in range(file_count):
        filename = f.read(260).split(b'\x00')[0].decode()
        print(f"  文件 {i}: {filename}")
    
    line_count = struct.unpack('i', f.read(4))[0]
    print(f"\n行号记录: {line_count}")
    for i in range(line_count):
        addr = struct.unpack('i', f.read(4))[0]
        file_idx = struct.unpack('i', f.read(4))[0]
        line = struct.unpack('i', f.read(4))[0]
        print(f"  地址 0x{addr:x} -> 文件 {file_idx}, 行 {line}")
EOF
```

### 方法 2：查看生成的汇编文件

```bash
# 编译时保留汇编文件
./lc test/test_hello.c -native --emit-asm -o /tmp/test -g

# 查看汇编代码（包含 .loc 指令）
cat /tmp/test.s | grep -A 3 "\.loc"
```

### 方法 3：使用调试脚本

```bash
# 使用 GDB 调试脚本
gdb -x test/gdb_debug.lav /tmp/test
```

## 📝 总结

### 当前成就

✅ **调试符号系统完全工作**：
- 字节码地址 → 源码行号映射正确
- `.ldb` 文件生成正常
- 函数名、文件名、行号都正确记录

✅ **汇编代码生成改进**：
- `.file` 指令正确生成
- `.loc` 指令插入成功
- 格式符合 GNU AS 语法

✅ **编译流程优化**：
- 调试模式下使用 GCC 汇编器
- 保留完整的调试信息

### 待解决问题

❌ **GDB 源码级调试**：
- 需要生成完整的 DWARF 调试段
- 或开发 GDB 插件加载 `.ldb` 文件

### 推荐路径

**短期**（1-2 天）：
1. 完善 `load_ldb.py` GDB 脚本
2. 编写完整的使用文档
3. 用户可以手动查询地址 → 行号映射

**中期**（3-5 天）：
1. 实现基础版 DWARF `.debug_line` 段生成
2. 支持 GDB `list` 命令
3. 实现真正的源码级调试

**长期**：
1. 完整 DWARF5 支持
2. 变量名、类型信息
3. IDE 集成

---

**现状**：GDB 可以正常调试 LavaX Native 程序，但只能看到汇编代码。源码行号映射已经完整记录在 `.ldb` 文件中，需要额外步骤才能在 GDB 中显示源码。

**下一步**：根据上述方案 A、B 或 C 选择实施路径。
