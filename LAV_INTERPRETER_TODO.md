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
- [x] 字节码定义 (从 code.h 复制)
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
- [x] LVCHAR - 局部 char 加载
- [x] LVINT - 局部 int 加载
- [x] LVLONG - 局部 long 加载
- [x] LGCHAR, LGINT, LGLONG - 局部变量地址加载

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

### 10. 系统调用
- [x] TK_PUTCHAR - 输出字符
- [x] TK_PRINTF - 格式化输出 (支持 %d, %x, %X, %c, %s, %ld, %lx)
- [x] TK_ABS - 绝对值
- [x] TK_RAND - 随机数
- [x] TK_SRAND - 设置随机种子
- [x] TK_GETMS - 获取毫秒时间
- [x] TK_EXIT0 - 带退出码退出

### 11. 变量存储
- [x] TK_LET - 变量赋值 (RamBits=16，无操作数，从栈获取编码)
- [x] CONLONG 存储编码处理 (0x820000=LVINT, 0x810000=LVCHAR, 0x840000=LVLONG)
- [x] 局部变量存储

### 12. 字符串处理
- [x] CONSTRING - 字符串常量加载 (压入代码段中的字符串地址)

### 13. 构建系统
- [x] Makefile 目标 `make interpreter`
- [x] 独立编译 lav_interpreter.c

---

## 待完成功能 📋

### 高优先级 🔴

- [ ] **全局变量存储指令**
  - [ ] VCHAR - 全局 char 存储
  - [ ] VINT - 全局 int 存储
  - [ ] VLONG - 全局 long 存储

- [ ] **指针操作指令**
  - [ ] TK_PTR - 指针解引用
  - [ ] TK_CPTR - 常量指针
  - [ ] TK_IPTR - int 指针
  - [ ] TK_LPTR - long 指针
  - [ ] TK_AX - 数组索引

- [ ] **类型转换**
  - [ ] TK_IcF - int 转 float
  - [ ] TK_FcI - float 转 int
  - [ ] TK_LcC - long 转 char
  - [ ] TK_LcI - long 转 int

- [ ] **字符串处理**
  - [ ] TK_STRCPY - 字符串复制
  - [ ] TK_STRLEN - 字符串长度

### 中优先级 🟡

- [ ] **结构体支持**
  - [ ] TK_LETX - 结构体成员访问
  - [ ] TK_IDX - 数组索引计算

- [ ] **特殊指令**
  - [ ] TK_PASS - 空操作
  - [ ] TK_VOID - void 返回
  - [ ] TK_DEBUG - 调试断点
  - [ ] TK_FUNCID - 函数 ID

- [ ] **Q 系列指令** (快速运算)
  - [ ] TK_QADD - 快速加法
  - [ ] TK_QSUB - 快速减法
  - [ ] TK_QMUL - 快速乘法
  - [ ] TK_QDIV - 快速除法

- [ ] **浮点运算** (如果支持)
  - [ ] TK_ADDff - float 加法
  - [ ] TK_MULff - float 乘法
  - [ ] TK_DIVff - float 除法

### 低优先级 🟢

- [ ] **系统调用扩展**
  - [ ] TK_GETCHAR - 获取字符输入
  - [ ] TK_DELAY - 延时
  - [ ] TK_MEMSET - 内存设置
  - [ ] TK_MEMCPY - 内存复制
  - [ ] TK_MEMMOVE - 内存移动
  - [ ] TK_SPRINTF - 格式化字符串

- [ ] **调试功能**
  - [ ] 单步执行模式
  - [ ] 断点支持
  - [ ] 寄存器查看
  - [ ] 栈回溯

- [ ] **性能优化**
  - [ ] 指令预取
  - [ ] 直接线程化 (Direct Threaded Code)
  - [ ] JIT 编译 (远期目标)

- [ ] **测试用例**
  - [ ] 完整功能测试套件
  - [ ] 性能基准测试
  - [ ] 与原生编译器输出对比

---

## 已知问题 ⚠️

1. **TK_ADDBP/TK_SUBBP 地址长度**
   - 当前实现假设 3 字节地址
   - 应根据 RamBits 动态调整 (16 位=2 字节，32 位=3 字节)

2. **复杂表达式测试失败**
   - 解释器测试程序部分测试输出不正确
   - 可能与局部变量偏移量计算有关

3. **未实现的系统调用**
   - 部分系统调用 ID 未实现
   - 需要完善系统调用表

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
  解释器测试.c       - 解释器功能测试
```

---

## 参考资料

- `code.h` - 字节码定义
- `cexp.c` - 代码生成逻辑
- `cdecl.c` - 声明处理
- `cmain.c` - 主编译流程
- `docs/编译器内部数据结构.md` - 数据格式说明

---

最后更新：2026-03-07