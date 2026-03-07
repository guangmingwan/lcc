# LavaX Interpreter 开发进度

## 项目说明
为 LavaX 编译器生成的 `.lav` 字节码文件创建解释执行器。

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
- [x] CONLONG - 4 字节常量加载
- [x] GCHAR - 全局 char 加载
- [x] GINT - 全局 int 加载
- [x] GLONG - 全局 long 加载
- [x] LVCHAR - 局部 char 加载
- [x] LVINT - 局部 int 加载
- [x] LVLONG - 局部 long 加载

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
- [x] TK_PRINTF - 格式化输出 (支持 %d, %x, %c, %s)
- [x] TK_ABS - 绝对值
- [x] TK_RAND - 随机数
- [x] TK_SRAND - 设置随机种子
- [x] TK_GETMS - 获取毫秒时间
- [x] TK_EXIT0 - 带退出码退出

### 11. 构建系统
- [x] Makefile 目标 `make interpreter`
- [x] 独立编译 lav_interpreter.c

---

## 待完成功能 📋

### 高优先级 🔴

- [x] **变量存储指令**
  - [x] CONLONG 高位编码存储 (局部变量 0x820000/0x810000/0x840000)
  - [x] CONLONG 高位编码存储 (全局变量 0x20000/0x10000/0x40000)
  - [x] TK_LET 指令 (0x35) - 基本实现完成，编码规则需进一步验证
  - [ ] VCHAR - 全局 char 存储
  - [ ] VINT - 全局 int 存储
  - [ ] VLONG - 全局 long 存储
  - [ ] LVCHAR+store - 局部 char 存储
  - [ ] LVINT+store - 局部 int 存储
  - [ ] LVLONG+store - 局部 long 存储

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
  - [ ] CONSTRING - 字符串常量加载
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

2. **变量存储指令未实现**
   - 无法执行赋值操作
   - 需要实现 V* 系列存储指令

3. **字符串常量处理**
   - CONSTRING 数据嵌入在代码段中
   - 需要正确跳过字符串数据

4. **重定位支持**
   - 全局变量地址重定位
   - 函数调用地址填充

---

## 编译和运行

```bash
# 编译解释器
make interpreter

# 编译 LavaX 程序
./lc test/定义测试.c -o test/定义测试.lav

# 运行解释器
./lav_interpreter test/定义测试.lav
```

---

## 文件结构

```
lav_interpreter.c    - 解释器主程序
Makefile            - 构建脚本 (interpreter 目标)
test/               - 测试文件目录
  解释器测试.c       - 解释器功能测试
  定义测试.c         - 基础定义测试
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
