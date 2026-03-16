# LavaX Interpreter 开发进度

## 项目说明
为 LavaX 编译器生成的 `.lav` 字节码文件创建解释执行器。

## .lav 文件格式

### 文件头定义（16字节，未定义的为将来保留，应为0）

| 偏移 | 字段 | 说明 |
|------|------|------|
| 0-2 | 魔数 | "LAV" (0x4C 0x41 0x56) |
| 3 | 版本 | 0x12 (18) |
| 4 | 保留 | 0 |
| 5-7 | 加载信息 | 小内存时: byte5为加载地址高8位(低8位为0), byte6-7为需加载的程序偏移<br>大内存时: 保留为0 |
| 8 | 标志位 | bit7: 0=小内存 1=大内存<br>bit5-6: 0=黑白 2=16灰度 3=256彩色<br>bit4: 0=无RAM对齐 1=RAM对齐<br>bit1: 0=固定宽高 1=自动宽高<br>bit0: 0=无触摸屏 1=有触摸屏 |
| 9 | 屏幕宽度 | 乘以16为屏幕宽度(0表示160) |
| 10 | 屏幕高度 | 乘以16为屏幕高度(0表示80) |
| 11-15 | 保留 | 为将来扩展，应为0 |

### 代码段结构（文件头后，从偏移 0x10 开始）

```
0x10: TK_SETSP [addr]    ; 设置栈指针 (addr: 2字节 RamBits=16, 3字节 RamBits>16)
      TK_JMP [main_addr] ; 跳转到 main 函数 (3字节地址)
      ... 函数代码 ...
```

---

## 已完成功能 ✅

### 1. 基础架构
- [x] 解释器主框架 (`lav_interpreter.c`)
- [x] 字节码定义 (从 code.h/comm.h 复制，完全匹配)
- [x] 解释器状态结构 (Interpreter)
  - [x] 代码段 (code, code_size)
  - [x] 运行时栈 (stack, stack_size, sp)
  - [x] 基址指针 (bp)
  - [x] 指令指针 (ip)
  - [x] 数据段 (data, data_size)
  - [x] 局部变量区 (local_vars)
- [x] 文件头解析
  - [x] 魔数验证 "LAV\0x12"
  - [x] RamBits 检测 (16/32 位)
  - [x] 入口地址获取 (0x10)

### 2. 栈操作
- [x] stack_push() - 压栈
- [x] stack_pop() - 弹栈

### 3. 数据加载指令
- [x] CONCHAR - 1 字节常量加载
- [x] CONINT - 2 字节常量加载
- [x] CONLONG - 4 字节常量加载 (含存储编码处理)
- [x] GCHAR - 全局 char 加载
- [x] GINT - 全局 int 加载
- [x] GLONG - 全局 long 加载
- [x] ACHAR, AINT, ALONG - 地址加载
- [x] LVCHAR - 局部 char 加载
- [x] LVINT - 局部 int 加载
- [x] LVLONG - 局部 long 加载
- [x] LGCHAR, LGINT, LGLONG - 局部变量地址加载
- [x] LACHAR, LAINT, LALONG - 局部地址加载
- [x] OFFSET, LOFFSET, LLONG - 偏移量计算

### 4. 算术运算
- [x] TK_ADD - 加法
- [x] TK_SUB - 减法
- [x] TK_MUL - 乘法
- [x] TK_DIV - 除法
- [x] TK_MOD - 取模

### 5. 位运算
- [x] TK_and - 按位与
- [x] TK_or - 按位或
- [x] TK_xor - 按位异或
- [x] TK_not - 按位取反
- [x] TK_AND, TK_OR, TK_NOT - 逻辑运算

### 6. 移位运算
- [x] TK_LSHIFT - 左移
- [x] TK_RSHIFT - 右移

### 7. 比较运算
- [x] TK_EQL - 等于
- [x] TK_NEQ - 不等于
- [x] TK_GT - 大于
- [x] TK_LS - 小于
- [x] TK_GEQ - 大于等于
- [x] TK_LEQ - 小于等于

### 8. 控制流指令
- [x] TK_JMP - 无条件跳转 (3 字节地址)
- [x] TK_JMPE - 条件跳转 (pop==0 时跳转)
- [x] TK_JMPN - 条件跳转 (pop!=0 时跳转)
- [x] TK_CALL - 函数调用
  - [x] 系统调用处理
  - [x] 用户函数调用
- [x] TK_EXIT - 退出程序

### 9. 栈帧管理
- [x] TK_SETSP - 设置栈指针
- [x] TK_ADDBP - 分配局部变量空间
- [x] TK_SUBBP - 释放局部变量空间
- [x] TK_pop - 弹出栈顶

### 10. 系统调用 (完整实现)
- [x] TK_PUTCHAR - 输出字符
- [x] TK_GETCHAR - 获取字符输入
- [x] TK_PRINTF - 格式化输出 (支持 %d, %x, %X, %c, %s, %ld, %lx)
- [x] TK_STRCPY - 字符串复制
- [x] TK_STRLEN - 字符串长度
- [x] TK_DELAY - 延时
- [x] TK_ABS - 绝对值
- [x] TK_RAND - 随机数
- [x] TK_SRAND - 设置随机种子
- [x] TK_GETMS - 获取毫秒时间
- [x] TK_EXIT0 - 带退出码退出
- [x] TK_MEMSET - 内存设置
- [x] TK_MEMCPY - 内存复制
- [x] TK_MEMMOVE - 内存移动
- [x] TK_SPRINTF - 格式化字符串 (基础实现)
- [x] TK_IS* 系列字符判断函数
- [x] TK_TOLOWER/TK_TOUPPER - 大小写转换
- [x] TK_SIN/TK_COS - 三角函数
- [x] 其他数学和工具函数

### 11. 变量存储
- [x] TK_LET - 变量赋值 (RamBits=16，无操作数，从栈获取编码)
- [x] VCHAR, VINT, VLONG - 全局变量存储
- [x] CONLONG 存储编码处理 (0x820000=LVINT, 0x810000=LVCHAR, 0x840000=LVLONG)
- [x] 局部变量存储 (支持 char/int/long 类型)

### 12. 字符串处理
- [x] CONSTRING - 字符串常量加载 (压入代码段中的字符串地址)

### 13. 自增自减
- [x] TK_INC - 前置/后置递增
- [x] TK_DEC - 前置/后置递减
- [x] TK_inc, TK_dec - 编码递增递减

### 14. 指针操作
- [x] TK_PTR - 指针解引用
- [x] TK_CPTR - 常量指针
- [x] TK_IPTR - int 指针
- [x] TK_LPTR - long 指针
- [x] TK_CIPTR, TK_CLPTR - 常量指针类型
- [x] TK_AX - 数组索引

### 15. 类型转换
- [x] TK_IcF - int 转 float (简化实现)
- [x] TK_FcI - float 转 int (简化实现)
- [x] TK_LcC - long 转 char
- [x] TK_LcI - long 转 int

### 16. 结构体支持
- [x] TK_LETX - 扩展变量赋值
- [x] TK_IDX - 数组索引计算

### 17. 特殊指令
- [x] TK_PASS - 空操作
- [x] TK_VOID - void 返回
- [x] TK_DEBUG - 调试断点
- [x] TK_FUNCID - 函数 ID

### 18. Q 系列快速运算指令
- [x] TK_QADD - 快速加法
- [x] TK_QSUB - 快速减法
- [x] TK_QMUL - 快速乘法
- [x] TK_QDIV - 快速除法
- [x] TK_QMOD - 快速取模
- [x] TK_QLSHIFT - 快速左移
- [x] TK_QRSHIFT - 快速右移
- [x] TK_QEQU - 快速等于
- [x] TK_QNEQ - 快速不等于
- [x] TK_QGREAT - 快速大于
- [x] TK_QLESS - 快速小于
- [x] TK_QGE - 快速大于等于
- [x] TK_QLE - 快速小于等于

### 19. 浮点运算 (简化实现)
- [x] TK_ADDff, TK_ADDf, TK_ADD0f - float 加法
- [x] TK_SUBff, TK_SUBf, TK_SUB0f - float 减法
- [x] TK_MULff, TK_MULf, TK_MUL0f - float 乘法
- [x] TK_DIVff, TK_DIVf, TK_DIV0f - float 除法
- [x] TK_LSf, TK_GTf, TK_EQLf, TK_NEQf, TK_LEQf, TK_GEQf - float 比较
- [x] TK_f0, TK_subf - float 其他操作

### 20. 构建系统
- [x] Makefile 目标 `make interpreter`
- [x] 独立编译 lav_interpreter.c
- [x] 链接数学库 (-lm)

---

## 待完成功能 📋

### 高优先级 🔴

- [x] **修复引用测试栈下溢问题**
  - [x] RamBits=32 模式下代码起始位置查找（全局数据在代码之前）

### 中优先级 🟡

- [x] **调试功能**
  - [x] 单步执行模式 (`-s` 参数)
  - [x] 断点支持 (`-b addr` 参数)
  - [x] 寄存器查看 (`-d` 参数)
  - [x] 栈状态显示

- [x] **补充缺失的系统调用**
  - [x] TK_SETSCREEN (133)
  - [x] TK_FILELIST (193)
  - [x] TK_FINDFILE (209)

### 低优先级 🟢

- [ ] **性能优化**
  - [ ] 指令预取
  - [ ] 直接线程化 (Direct Threaded Code)
  - [ ] JIT 编译 (远期目标)

- [ ] **测试用例完善**
  - [ ] 完整功能测试套件
  - [ ] 性能基准测试
  - [ ] 与原生编译器输出对比

---

## 已修复问题 ✅

1. ~~系统调用枚举与 comm.h 不一致~~ - 已修复，枚举完全匹配
2. ~~printf %s 不支持局部变量区域地址~~ - 已修复，正确区分代码段和局部变量
3. ~~TK_LET 存储时未根据类型正确存储~~ - 已修复，支持 char/int/long 类型
4. ~~系统调用返回值未压栈~~ - 已修复
5. ~~strlen/strcpy 字符串地址判断错误~~ - 已修复，正确判断代码段和局部变量区域
6. ~~TK_ADDBP 操作数格式错误~~ - 已修复，现在正确读取 2/3 字节地址 + 1 字节 many 参数
7. ~~TK_PASS 操作数未读取~~ - 已修复，现在正确读取 1 字节操作数
8. ~~RamBits=32 模式下 READ_OPERAND 读取 4 字节而非 3 字节~~ - 已修复
9. ~~快速运算指令操作数长度错误~~ - 已修复，快速运算指令现在总是使用 2 字节操作数
10. ~~越界访问导致段错误~~ - 已修复，添加了边界检查
11. ~~复杂结构体测试段错误~~ - 已修复，增加局部变量区域大小
12. ~~RamBits=32 模式代码起始位置错误~~ - 已修复，现在正确查找 TK_SETSP 指令位置
13. ~~函数返回地址被覆盖~~ - 已修复，增加 TK_ADDBP 预留临时栈空间
14. ~~0x00 字节导致未知操作码警告~~ - 已修复，将 0x00 作为 NOP 处理
13. ~~TK_SUBBP 函数返回地址错误~~ - 已修复，正确从 stack[BP-1] 和 stack[BP-2] 读取旧 BP 和返回地址
14. ~~TK_ADDBP 栈空间不足导致返回地址被覆盖~~ - 已修复，增加预留临时栈空间，确保函数执行时 SP 不会降到 BP-2 以下

---

## 已知问题 ⚠️

### 测试结果汇总 (2026-03-08)

**通过: 27/27 (100%)**

| 状态 | 文件 | 备注 |
|------|------|------|
| ✅ | 变参函数.lav | |
| ✅ | 变参函数_new.lav | |
| ✅ | 博士失踪记.lav | 已修复 - 栈帧管理问题 |
| ✅ | 定义测试.lav | |
| ✅ | 多任务.lav | 已修复 - Protothread 协作式多任务正常工作 |
| ✅ | 复杂宏定义.lav | |
| ✅ | 解释器测试.lav | |
| ✅ | 局部变量任意位置.lav | |
| ✅ | 三目宏.lav | |
| ✅ | 引用测试.lav | |
| ✅ | deref.lav | |
| ✅ | hello.lav | |
| ✅ | loop_test.lav | |
| ✅ | point测试.lav | 0x00 填充字节问题已修复 |
| ✅ | pointer_test.lav | |
| ✅ | printf_test.lav | |
| ✅ | simple.lav | |
| ✅ | simple_printf.lav | |
| ✅ | simple_ptr.lav | |
| ✅ | simple_va_test.lav | |
| ✅ | strcpy_strlen_test.lav | |
| ✅ | struct测试.lav | |
| ✅ | switch.lav | |
| ✅ | test_memset2.lav | |
| ✅ | test_memset.lav | |
| ✅ | test_new_instructions.lav | |
| ✅ | test_syscall.lav | |

### 问题分析

~~1. **point测试.lav**:~~ 
   ~~浮点数格式化输出问题，`%f` 输出乱码后跳转到地址 131~~
   ~~可能是 sprintf 浮点数支持不完整~~
   
   **已修复**: 编译器生成的字节码中包含 0x00 填充字节，现已作为 NOP 处理

---

## 编译和运行

```bash
# 编译解释器
make interpreter

# 编译 LavaX 程序
./lc test/hello.c -o test/hello.lav

# 运行解释器
./lav_interpreter test/hello.lav
```

---

## 文件结构

```
lav_interpreter.c    - 解释器主程序
Makefile            - 构建脚本 (interpreter 目标)
test/               - 测试文件目录
  hello.c           - 简单 hello world 测试
  simple.c          - 最简单测试
  test_memset.c     - memset 测试
  test_syscall.c    - 系统调用测试
  strcpy_strlen_test.c - 字符串测试
```

---

## 参考资料

- `code.h` - 字节码定义
- `comm.h` - 系统调用枚举
- `cexp.c` - 代码生成逻辑
- `cdecl.c` - 声明处理
- `cmain.c` - 主编译流程
- `docs/编译器内部数据结构.md` - 数据格式说明

---

最后更新：2026-03-08

### 最近修复 (2026-03-08)

**核心问题：函数调用栈帧管理**

在函数执行过程中，栈指针（SP）会随着 push/pop 操作变化。当 SP 降到 BP 以下时，后续的 push 操作会覆盖保存在 `stack[BP-2]` 和 `stack[BP-1]` 的返回地址和旧 BP 值，导致函数返回时跳转到错误地址。

**修复方案：**

1. **TK_ADDBP** - 增加预留临时栈空间
   - 从最小 4 个元素增加到 `(operand/4 + 8)` 个元素，最小 16 个
   - 确保函数执行时有足够的临时栈空间，防止 SP 降到 BP-2 以下

2. **TK_SUBBP** - 修复返回逻辑
   - 正确读取 `stack[BP-1]` 为旧 BP，`stack[BP-2]` 为返回地址
   - 恢复 SP 到 `BP-2`（调用前的状态）

---

### 最新更新 (2026-03-08 续)

**构建系统改进：**
- `lav_interpreter_sdl` 重命名为 `lvm` (LavaX Virtual Machine)
- Makefile 默认编译 `lc` 和 `lvm`
- `make install` 安装 `lc` 和 `lvm` 到 `/usr/local/bin`
- 修复 Makefile 重复目标警告

**printf 浮点数支持：**
- 添加 `%f` 格式支持
- 添加 `%.Nf` 精度修饰符支持 (如 `%.2f`, `%.4f`)
- 测试验证: `printf("pi=%f\n", 3.14159)` 输出 `pi=3.141590`
- 测试验证: `printf("pi=%.2f\n", 3.14159)` 输出 `pi=3.14`

**Sin/Cos 函数修复：**
- 返回值从 `sin(x)*1000` 修正为 `sin(x)*1024` (符合文档规范)
- 测试验证: `Sin(90)=1024`, `Cos(0)=1024`

**测试文件整理：**
- 所有 test 目录的 .c 文件统一添加 `test_` 前缀
- 所有 `getchar()` 调用前添加 `printf("请按任意键继续...");`
- 简化重复的提示信息

**测试结果：**
- 32 个测试通过
- `test_struct测试.lav` 存在编译器生成的结构体数组索引问题（非解释器问题）

---

## 编译和运行

```bash
# 编译 (默认编译 lc 和 lvm)
make

# 安装到 /usr/local/bin
make install

# 编译 LavaX 程序
./lc test/hello.c -o test/hello.lav

# 运行解释器 (非图形)
./lvm test/hello.lav

# 运行解释器 (图形模式)
./lvm -g test/test_graphics.lav

# 运行所有测试
make run_tests
```

---

### 最新更新 (2026-03-09)

**SDL2 图形修复：**

1. **CONCHAR 有符号问题修复**
   - 问题：CONCHAR 使用 `(int8_t)operand`，导致大于 127 的值变成负数
   - 修复：改为 `(uint8_t)operand`
   - 影响：Block(50, 50, 200, 150, 1) 的参数现在正确传递

2. **TK_DELAY SDL 模式支持**
   - 在 GUI 模式下使用 SDL_Delay 并刷新窗口
   - 处理 SDL 事件（窗口关闭）
   - 约 60 FPS 刷新率

3. **TK_JMP/TK_CALL 地址大小修复**
   - 根据 RamBits 使用 2 字节或 3 字节地址
   - RamBits=16 时使用 2 字节地址

4. **gui_draw_char 颜色问题修复**
   - 添加 `gui_set_pixel_color()` 函数支持直接 RGBA 颜色
   - 文字绘制现在使用正确的颜色值

**测试结果：**
- 所有非图形测试通过 (27/27)
- GUI 图形程序正常运行，可以显示图形内容
