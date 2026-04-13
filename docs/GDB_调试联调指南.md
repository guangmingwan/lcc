# LavaX Native GDB 单步调试联调指南

## 一、快速开始

### 1. 编译带调试信息的原生程序

```bash
# 编译 test_hello.c 为原生可执行文件
./lc test/test_hello.c -native --emit-asm -o /tmp/test_hello -g

# 运行测试
/tmp/test_hello
# 输出: Hello Lava!
```

### 2. GDB 基础调试

```bash
# 启动 GDB
gdb /tmp/test_hello

# 常用命令
(gdb) break main          # 在 main 函数设置断点
(gdb) run                 # 运行程序
(gdb) disassemble         # 查看反汇编
(gdb) stepi               # 单步执行一条机器指令
(gdb) nexti               # 单步执行（跳过函数调用）
(gdb) info registers      # 查看所有寄存器
(gdb) print $rax          # 查看寄存器值
(gdb) continue            # 继续执行
```

### 3. 批量调试（无需交互）

```bash
# 使用调试脚本
gdb -x test/gdb_debug.lav /tmp/test_hello

# 或使用命令行参数
gdb -nx -batch \
  -ex "break main" \
  -ex "run" \
  -ex "disassemble" \
  -ex "stepi" \
  -ex "info registers" \
  -ex "quit" \
  /tmp/test_hello
```

## 二、test_hello.c 调试实例解析

### 程序结构

```c
int main() {
    printf("Hello Lava!\n");
}
```

### 编译后的函数映射

| LavaX 函数 | 生成的汇编标签 | 说明 |
|-----------|--------------|------|
| main() | `_start` → `main` → `L_29` | 程序入口 → 包装函数 → 函数体 |

### 执行流程

```
_start (程序入口)
  ↓
  初始化栈帧 (xorq %rbp, %rbp; movq %rsp, %rbp)
  ↓
  call main (包装函数)
  ↓
  lrt_create() - 创建图形上下文
  ↓
  lrt_init_data() - 初始化全局数据区
  ↓
  call L_29 (main 函数体)
  ↓
  printf("Hello Lava!\n")
  ↓
  lrt_destroy() - 清理资源
  ↓
  exit(0)
```

### GDB 断点设置示例

```gdb
# 1. 断在程序入口
break _start

# 2. 断在 main 包装函数
break main

# 3. 断在 main 函数体（实际代码）
break L_29

# 4. 断在 printf 调用前
break *L_29+31

# 5. 断在 lrt_init_data
break lrt_init_data
```

### 关键指令调试

```gdb
# 查看 printf 格式字符串
(gdb) break L_29
(gdb) run
(gdb) stepi           # sub $0x1000,%rsp
(gdb) stepi           # push $0x0
(gdb) stepi           # lea .L_str_0(%rip),%rax
(gdb) info registers rax
rax            0x55555555900e      93824992256014
(gdb) x/s $rax
0x55555555900e: "Hello Lava!\n"

# 查看 printf 调用参数
(gdb) break *L_29+31  # printf 调用前
(gdb) continue
(gdb) info registers rdi  # 第一个参数（格式字符串）
rdi            0x55555555900e      93824992256014
(gdb) x/s $rdi
0x55555555900e: "Hello Lava!\n"
(gdb) info registers rax  # 参数数量
rax            0x1                 1
```

## 三、汇编代码结构解析

### test_hello.s 关键段

```assembly
# 1. 程序入口
.section .text
.globl _start
.globl main
_start:
    xorq %rbp, %rbp          # 清空基址指针
    movq %rsp, %rbp          # 保存栈指针
    andq $-16, %rsp          # 16 字节对齐栈
    call main                # 调用 main 包装函数
    movq %rax, %rdi          # 返回值作为 exit 参数
    call exit                # 退出程序

# 2. main 包装函数
main:
    pushq %rbp
    movq %rsp, %rbp
    movq $160, %rdi          # 屏幕宽度
    movq $80, %rsi           # 屏幕高度
    xorq %rdx, %rdx          # 颜色模式
    call lrt_create          # 创建图形上下文
    movq %rax, %r12          # 保存上下文
    leaq .L_lav_data(%rip), %rdi  # 数据段地址
    movq $13, %rsi           # 数据段长度
    call lrt_init_data       # 初始化全局数据
    call L_29                # 调用 main 函数体
    movq %rax, %r13          # 保存返回值
    movq %r12, %rdi
    call lrt_destroy         # 清理资源
    movq %r13, %rax
    leave
    ret

# 3. main 函数体（L_29）
L_29:
    pushq %rbp
    movq %rsp, %rbp
    subq $4096, %rsp         # 分配局部变量空间
    # ... printf 代码 ...
    leave
    ret

# 4. 数据段
.section .rodata
.L_lav_data:
    .byte 3, 64, 0, 0, 0, 56, 0, 0, 0, 59, 29, 0, 0, 0

# 5. 字符串常量
.L_str_0:
    .byte 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x20, 0x4c, 0x61, 0x76, 0x61, 0x21, 0x0a, 0
    # "Hello Lava!\n\0"
```

## 四、常用调试场景

### 场景 1：调试 printf 参数传递

```gdb
# 目标：验证 printf 参数是否正确传递
(gdb) break L_29
(gdb) run
(gdb) stepi    # 重复执行直到 printf 调用前
(gdb) x/i $pc  # 查看当前指令
(gdb) info registers rdi rax
# rdi = 格式字符串地址
# rax = 参数数量
(gdb) x/s $rdi  # 查看格式字符串内容
(gdb) continue  # 继续执行，查看输出
```

### 场景 2：调试全局数据初始化

```gdb
# 目标：验证 lrt_init_data 是否正确初始化数据
(gdb) break lrt_init_data
(gdb) run
(gdb) info registers rdi rsi
# rdi = 数据段源地址
# rsi = 数据段长度
(gdb) x/20bx $rdi  # 查看源数据
(gdb) finish       # 执行完函数
(gdb) x/20bx &gvar_data  # 查看目标数据
```

### 场景 3：调试函数调用和返回

```gdb
# 目标：验证函数调用栈帧正确性
(gdb) break L_29
(gdb) run
(gdb) info frame  # 查看当前栈帧
(gdb) disassemble  # 查看函数代码
(gdb) stepi       # 单步执行
(gdb) info registers rbp rsp  # 查看栈指针变化
(gdb) x/10a $rsp  # 查看栈内容
```

### 场景 4：调试数据段访问

```gdb
# 目标：验证全局变量读写正确性
(gdb) break *L_29+66  # 数据段访问指令
(gdb) continue
(gdb) info registers rax
(gdb) x/x &gvar_data  # 查看全局数据区
(gdb) print/x gvar_data
```

## 五、调试技巧

### 1. 查看 LavaX 编码地址解码

LavaX 使用特殊的地址编码格式：`(type_tag << 48) | offset`

```gdb
# 查看编码地址
(gdb) print/x $rdi
# 提取类型标记
(gdb) print/x $rdi >> 48
# 提取偏移量
(gdb) print/x ($rdi << 16) >> 16
```

### 2. 查看栈平衡

```gdb
# 在函数入口和出口查看栈指针
(gdb) break L_29
(gdb) run
(gdb) info registers rsp rbp
(gdb) finish
(gdb) info registers rsp rbp
# 应该恢复到进入函数时的值
```

### 3. 追踪运行时函数调用

```gdb
# 设置运行时函数断点
(gdb) break lrt_create
(gdb) break lrt_init_data
(gdb) break lrt_stack_printf
(gdb) break lrt_destroy

# 查看调用栈
(gdb) where
(gdb) backtrace
```

### 4. 查看字符串转换

```gdb
# 查看 UTF-8 字符串
(gdb) set charset UTF-8
(gdb) x/s 0x...

# 查看 GBK 编码字符串（字节码中的原始格式）
(gdb) set charset GBK
(gdb) x/s 0x...
```

## 六、已知问题和 TODO

### 当前限制

1. **无源码级调试**：GDB 只能看到汇编，无法关联到 `.c` 源码行号
2. **无变量名信息**：只能使用寄存器名和内存地址
3. **无函数名映射**：LavaX 函数名被编译为 `L_xxx` 标签

### 下一步改进

1. **生成 `.loc` 指令**：在汇编中插入源码行号映射
   ```assembly
   .loc 1 1 0  # 文件 1, 行 1, 列 0
   ```

2. **生成 DWARF 调试信息**：完整的调试符号表
   ```assembly
   .file 1 "test/test_hello.c"
   .loc 1 1 0
   ```

3. **保留函数名**：将 `L_29` 改为 `main_body` 等有意义的名称

4. **自动生成 GDB 脚本**：根据编译输出自动生成断点和符号映射

## 七、参考命令速查

| 命令 | 说明 |
|------|------|
| `gdb ./program` | 启动 GDB |
| `break main` | 在 main 函数设置断点 |
| `run` | 运行程序 |
| `disassemble` | 查看反汇编 |
| `stepi` / `si` | 单步执行一条指令 |
| `nexti` / `ni` | 单步执行（跳过调用） |
| `info registers` | 查看所有寄存器 |
| `print $rax` | 查看寄存器值 |
| `x/s $rdi` | 查看内存字符串 |
| `x/20bx $addr` | 查看 20 字节十六进制 |
| `continue` / `c` | 继续执行 |
| `where` / `bt` | 查看调用栈 |
| `info frame` | 查看栈帧信息 |
| `finish` | 执行完当前函数 |
| `quit` / `q` | 退出 GDB |

## 八、测试验证清单

### 基础调试

- [x] GDB 可以断在 main 函数
- [x] GDB 可以单步执行
- [x] GDB 可以查看寄存器
- [x] GDB 可以查看内存
- [x] 程序正常退出

### 进阶调试

- [x] GDB 可以断在 L_29 函数
- [x] GDB 可以查看 printf 参数
- [x] GDB 可以查看字符串
- [x] GDB 可以查看调用栈
- [x] GDB 可以查看栈帧

### 待验证

- [ ] 调试全局变量访问
- [ ] 调试数组访问
- [ ] 调试指针解引用
- [ ] 调试函数调用
- [ ] 调试控制流（循环、条件）
