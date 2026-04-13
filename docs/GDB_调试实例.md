# LavaX Native GDB 单步调试联调实例

## 🎯 实战演示：从编译到定位段错误

### 第一步：编译测试程序

```bash
cd /home/netwan/myprojects/Lc-linux

# 编译 test_hello.c（简单程序）
./lc test/test_hello.c -native --emit-asm -o /tmp/test_hello -g

# 编译 test_printf.c（复杂程序，有多个 printf 和字符串）
./lc test/test_printf.c -native --emit-asm -o /tmp/test_printf_bin -g
```

### 第二步：运行并观察问题

```bash
# test_hello 正常运行
/tmp/test_hello
# 输出: Hello Lava!

# test_printf 出现段错误
/tmp/test_printf_bin
# 输出:
# s1 addr=1678180544
# s1[0]=00 s1[1]=00 s1[2]=00
# s1=
# (段错误)
```

### 第三步：启动 GDB 定位崩溃

```bash
# 方法 1：GDB 交互模式
gdb /tmp/test_printf_bin
(gdb) run
# 程序崩溃，显示信号
# Program received signal SIGBUS, Bus error.
# 0x000055555555524f in L_37 ()

# 方法 2：GDB 批量调试（推荐）
gdb -nx -batch \
  -ex "run" \
  -ex "backtrace" \
  -ex "info registers" \
  -ex "disassemble" \
  -ex "quit" \
  /tmp/test_printf_bin
```

### 第四步：分析崩溃现场

从 GDB 输出中提取关键信息：

```
Program received signal SIGBUS, Bus error.
0x000055555555524f in L_37 ()

# 调用栈
#0  0x000055555555524f in L_37 ()
#1  0x000055555555510c in main ()

# 崩溃时寄存器状态
rip            0x55555555524f      0x55555555524f <L_37+307>
rcx            0x2000              8192
rbp            0x7fffffffdd30      0x7fffffffdd30

# 崩溃指令
=> 0x000055555555524f <+307>:   movswq -0x1000(%rbp,%rcx,2),%rax
```

**分析：**
1. **崩溃指令**：`movswq -0x1000(%rbp,%rcx,2),%rax`
   - 这是一条数组访问指令：`array[rcx]`，每个元素 2 字节
   - 基址：`-0x1000(%rbp)` 是局部变量数组
   - 索引：`rcx = 0x2000 = 8192`

2. **问题根因**：索引 `8192` 太大，超出了数组范围
   - 计算访问地址：`rbp - 0x1000 + 8192 * 2 = rbp - 0x1000 + 0x4000`
   - 这是一个远超局部变量空间范围的地址

3. **LavaX 编码地址问题**：`0x2000` 实际上是 LavaX 的全局变量编码地址
   - 应该是 `gvar_data + 0`（全局数据区偏移 0）
   - 但被直接当作数组索引使用

### 第五步：深入调试函数执行

```gdb
# 在 L_37 函数入口设置断点
(gdb) break L_37
(gdb) run

# 单步执行，观察每条指令
(gdb) stepi
(gdb) stepi
(gdb) stepi

# 查看寄存器变化
(gdb) info registers rax rcx rdx

# 查看内存访问
(gdb) x/20bx $rbp-0x1000
(gdb) x/s 0x55555555900f  # 查看格式字符串

# 继续执行到崩溃
(gdb) continue
```

### 第六步：查看汇编源码对应关系

```bash
# 查看生成的汇编文件
cat /tmp/test_printf_bin.s | grep -A 30 "L_37:"
```

关键代码段：
```assembly
L_37:
    pushq %rbp
    movq %rsp, %rbp
    subq $0x1000, %rsp         # 分配局部变量空间
    
    # addr p = s1;
    movabs $0x4fffffffff014, %rax   # LavaX 编码地址
    pushq %rax
    pushq $0x2000                   # 全局变量地址
    popq %rax
    # ... LavaX 地址解码 ...
    movq %rax, (%rdi)               # 存储到局部变量 p
    
    # printf("s1 addr=%d\n", p);
    leaq .L_str_0(%rip), %rax       # 格式字符串
    pushq %rax
    # ... 参数准备 ...
    call printf@PLT
    
    # ... 更多 printf 调用 ...
    
    # 崩溃点：数组访问
    popq %rcx                       # rcx = 0x2000 (错误的索引)
    movswq -0x1000(%rbp,%rcx,2),%rax  # 💥 段错误！
```

### 第七步：修复建议

问题出在 **LavaX 编码地址未正确解码**：

1. **问题代码**：`char s1[] = "馬";`
   - 编译器生成了全局数据区初始化
   - 但在访问时，`0x2000` 被当作数组索引而非编码地址

2. **修复方向**：
   - 在数组访问指令中添加 LavaX 地址解码逻辑
   - 检测 `0x2000-0xFFFF` 范围的地址，转换为 `gvar_data + offset`
   - 类似已有的 TK_LET、TK_PTR 解码逻辑

3. **相关代码位置**：
   - `lavaCC/native.c` 中的数组访问指令生成
   - 可能需要添加类似 TK_GCHAR 的地址解码

## 📊 调试技巧总结

### 技巧 1：快速定位崩溃指令

```bash
# 一行命令定位崩溃
gdb -nx -batch -ex "run" -ex "disassemble" -ex "quit" ./program 2>&1 | grep "=>"
```

### 技巧 2：查看崩溃时的变量值

```gdb
# 查看寄存器（可能是变量值）
(gdb) print/x $rax
(gdb) print/d $rcx

# 查看内存（可能是数组或字符串）
(gdb) x/10bx $address      # 10 字节十六进制
(gdb) x/s $address          # 字符串
(gdb) x/5dw $address        # 5 个十进制字
```

### 技巧 3：追踪函数调用

```gdb
# 查看所有运行时函数调用
(gdb) break lrt_init_data
(gdb) break lrt_stack_printf
(gdb) break printf@plt

# 每次断点命中时查看调用栈
(gdb) where
```

### 技巧 4：对比正常和异常流程

```bash
# 正常流程（test_hello）
gdb -nx -batch -ex "break L_29" -ex "run" -ex "continue" /tmp/test_hello

# 异常流程（test_printf）
gdb -nx -batch -ex "break L_37" -ex "run" -ex "continue" /tmp/test_printf_bin
```

## 🔍 常见问题模式

### 模式 1：段错误 (SIGSEGV/SIGBUS)

**症状**：程序崩溃，GDB 显示访问无效地址

**调试步骤**：
1. `run` → 观察崩溃位置
2. `disassemble` → 查看崩溃指令
3. `info registers` → 查看地址寄存器
4. 分析地址是否合法

**常见原因**：
- LavaX 编码地址未解码
- 数组越界
- 空指针解引用
- 栈溢出

### 模式 2：错误输出

**症状**：程序不崩溃，但输出错误

**调试步骤**：
1. `break printf` → 断在输出函数
2. `info registers rdi` → 查看格式字符串
3. `x/s $rdi` → 查看字符串内容
4. 检查参数是否正确传递

### 模式 3：无限循环

**症状**：程序不退出

**调试步骤**：
1. `Ctrl+C` → 中断程序
2. `disassemble` → 查看当前位置
3. `info registers` → 查看循环变量
4. 分析循环条件

## 🛠️ GDB 命令速查表

| 命令 | 缩写 | 说明 |
|------|------|------|
| `break function` | `b` | 设置断点 |
| `run` | `r` | 运行程序 |
| `stepi` | `si` | 单步执行一条指令 |
| `nexti` | `ni` | 单步执行（跳过调用） |
| `continue` | `c` | 继续执行到下一个断点 |
| `disassemble` | `disas` | 查看反汇编 |
| `info registers` | `info reg` | 查看所有寄存器 |
| `print $reg` | `p` | 查看寄存器值 |
| `x/s $addr` | `x` | 查看内存字符串 |
| `backtrace` | `bt` | 查看调用栈 |
| `quit` | `q` | 退出 GDB |
| `finish` | `fin` | 执行完当前函数 |
| `info frame` | | 查看栈帧信息 |
| `x/20bx $addr` | | 查看 20 字节十六进制 |

## 📝 调试笔记模板

```markdown
## 调试记录 - [日期]

### 程序信息
- 源码：test/xxx.c
- 编译：`./lc test/xxx.c -native -o /tmp/xxx -g`
- 运行：`/tmp/xxx`

### 问题描述
- 现象：段错误 / 错误输出 / 无限循环
- 位置：函数 L_xxx，偏移 +yyy

### GDB 分析
```bash
# 崩溃指令
disas
=> 0x... : instruction

# 寄存器状态
info registers

# 调用栈
bt
```

### 根因分析
- ...

### 修复方案
- ...
```

## ✅ 调试检查清单

### 编译阶段
- [ ] 使用 `-native` 参数
- [ ] 使用 `--emit-asm` 保留汇编文件
- [ ] 使用 `-g` 生成调试符号
- [ ] 编译成功（PASS OK）

### 运行阶段
- [ ] 程序能正常运行
- [ ] 输出符合预期
- [ ] 退出码为 0

### 调试阶段
- [ ] GDB 可以启动
- [ ] 可以设置断点
- [ ] 可以单步执行
- [ ] 可以查看寄存器
- [ ] 可以查看内存
- [ ] 可以查看调用栈

### 分析阶段
- [ ] 定位崩溃位置
- [ ] 分析崩溃指令
- [ ] 检查寄存器值
- [ ] 确定问题根因
- [ ] 制定修复方案

## 🎓 实战案例索引

| 案例 | 程序 | 问题 | 调试技巧 |
|------|------|------|----------|
| 案例 1 | test_hello.c | 正常运行 | 基础调试流程 |
| 案例 2 | test_printf.c | 段错误 | 定位崩溃指令 |
| 案例 3 | test_array.c | 数组越界 | 查看索引值 |
| 案例 4 | test_ptr.c | 指针解引用 | 地址解码检查 |
| 案例 5 | test_loop.c | 无限循环 | 中断查看位置 |

---

**下一步**：根据调试结果修复 native.c 中的数组访问地址解码逻辑。
