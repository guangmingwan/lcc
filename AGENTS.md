# LavaX 编译器与虚拟机项目

## 项目概述

LavaX 是一个嵌入式 C 语言编译器和虚拟机系统，用于编译和运行 `.lav` 格式的 LavaX 程序。该项目最初面向手持计算设备（电子词典、掌上电脑等），现已支持跨平台运行（Linux、Windows、macOS）。

**核心组件：**

| 组件 | 说明 |
|------|------|
| `lc` | LavaX 编译器，将 C 源码编译为 `.lav` 字节码 |
| `lpp` | LPP 预处理器（基于 TinyCC 移植），替代 GNU cpp |
| `lvm1` | SDL1 版虚拟机，支持控制台 stdout/stdin |
| `lvm2` | SDL2 版虚拟机，纯 GUI 模式 |

## 项目结构

```
Lc-linux/
├── configure, Makefile, build.sh          # 构建系统
├── common/                # 共享模块
│   ├── ldb.c/h           # 调试器模块
│   ├── platform.h        # 平台抽象接口
│   ├── platform_win.c    # Windows 平台实现
│   └── platform_posix.c  # POSIX 平台实现
├── lavaCC/                # LavaX 编译器
│   ├── main.c            # 主程序入口
│   ├── pre.c             # 预处理器
│   ├── lex.c             # 词法分析
│   ├── exp.c             # 表达式解析
│   ├── decl.c            # 声明解析
│   ├── code.h, comm.h    # 核心头文件
│   └── debug.c/h         # 调试支持
├── lavaVM/                # SDL2 虚拟机实现
│   ├── main.c            # 主程序入口
│   ├── lava.c            # 字节码解释器核心
│   ├── graph_vw.c/h      # 图形库（VDC、绘图函数）
│   ├── lcd.c             # 调色板、缩放算法
│   ├── font.c            # 字体渲染
│   ├── gui.c             # GUI 相关
│   └── file.c, hardware.c, utf8gb.c 等
├── lavaInterpreter/       # SDL1 虚拟机实现（兼容旧版）
├── lavaPP/                # 预处理器（TinyCC 移植）
├── lavaRuntime/           # 运行时库（原生编译支持）
│   ├── lava_rt.c/h       # 运行时核心
│   ├── font.c            # 字体支持
│   └── graph/            # 图形库（VDC 实现）
├── lavaDecompiler/       # 反编译器
├── test/                 # 测试用例（.c 源文件）
├── docs/                 # 文档
├── games/                # 示例游戏
├── src/                  # 共享图形模块源码
├── scripts/              # 构建脚本
├── npm/                  # npm 包发布
└── LavaXOS/              # 操作系统镜像目录
```

## 构建命令

### 配置与编译

```bash
# 配置（检测依赖、生成 Makefile.config）
./configure

# 编译全部组件
make all

# 仅编译编译器
make lc

# 编译调试版本
make debug

# 编译单个组件
make lvm1      # SDL1 虚拟机
make lvm2      # SDL2 虚拟机
make lpp       # 预处理器

# 清理
make clean

# 安装到 /usr/local/bin
make install
```

### 运行测试

```bash
# 编译并运行单元测试
make test

# 编译 test/ 目录下的所有 .c 文件为 .lav
make build_tests

# 运行所有 .lav 测试文件
make run_tests
```

### 使用编译器

```bash
# 基本编译
./lc source.c -o output.lav

# 允许任意位置定义局部变量（C99 风格）
./lc source.c -o output.lav -a

# 显示调试信息
./lc source.c -o output.lav -v

# 显示帮助
./lc --help
```

### 运行虚拟机

```bash
# 运行 .lav 程序
./lvm2 game.lav

# 打开目录（自动查找第一个 .lav 文件）
./lvm2 /path/to/games/

# 不带参数（加载默认 Shell）
./lvm2
```

## LavaX 语言特性

LavaX 是类 C 语言，针对嵌入式和跨平台进行了优化。

### 数据类型

| 类型 | 说明 |
|------|------|
| `char` | 8 位无符号整数 (0-255) |
| `int` | 16 位有符号整数 (-32768~32767) |
| `long` | 32 位有符号整数 |
| `float` | 32 位 IEEE 浮点数 |
| `addr` | 32 位内存地址（long 别名） |

### 新增语法特性

- `typedef` 类型定义
- `enum` 枚举类型
- `#encoding utf8` UTF-8 源码支持
- 局部变量任意位置定义（`-a` 参数）
- 变参函数
- 复杂宏定义
- `switch` 语句
- 三目运算符 (`A ? B : C`)
- `yield` 语句（编译期协程）

### LavaX 特殊指令

```
#width, #height, #color, #pen, #autoscreen
#watch, #secret, #loadall, #bigram, #encoding
```

### 指针与引用

LavaX 的指针与 C 语言有所不同：

```c
// 指针使用
int a;
addr b = &a;          // b 是指向 a 的指针
int value = (int *)b; // 从地址取 int 值（注意：与 C 不同）
char ch = *b;         // 等价于 (char *)b

// 引用使用
int &ref;
&ref = &a;            // 引用赋值
ref = 5;              // 等价于 a = 5
```

## 图形系统

### 图形模式

| 模式 | 说明 |
|------|------|
| 2 色 | 黑白/黑绿（文曲星风格） |
| 16 色 | 灰度模式 |
| 256 色 | 彩色模式 |

### 核心 API

```c
// 屏幕控制
void SetScreen(int mode);
void ClearScreen();
void Refresh();

// 图形绘制
void Point(int x, int y, int type);
void Line(int x0, int y0, int x1, int y1, int type);
void Box(int x0, int y0, int x1, int y1, int fill, int type);
void Circle(int x, int y, int r, int fill, int type);
void Ellipse(int x, int y, int a, int b, int fill, int type);
void Block(int x0, int y0, int x1, int y1, int type);

// 文本
void TextOut(int x, int y, addr str, int mode);
void Locate(int y, int x);

// 图形块操作
void WriteBlock(int x, int y, int w, int h, int mode, addr data);
void GetBlock(int x, int y, int w, int h, int mode, addr data);

// 颜色控制
void SetGraphMode(int mode);
void SetFgColor(int color);
void SetBgColor(int color);
void SetPalette(int index, int r, int g, int b);
void Fade(int bright);
```

### 绘图模式 (type 参数)

| 值 | 说明 |
|----|------|
| 0 | 用背景色绘制 |
| 1 | 用前景色绘制 |
| 2 | 异或（XOR） |

## 字节码指令

编译器生成的字节码定义在 `comm.h` 中，主要指令包括：

| 类别 | 指令示例 |
|------|----------|
| 算术 | `TK_ADD`, `TK_SUB`, `TK_MUL`, `TK_DIV`, `TK_MOD` |
| 逻辑 | `TK_AND`, `TK_OR`, `TK_NOT`, `TK_XOR` |
| 比较 | `TK_EQL`, `TK_NEQ`, `TK_LEQ`, `TK_GEQ`, `TK_GT`, `TK_LS` |
| 移位 | `TK_LSHIFT`, `TK_RSHIFT` |
| 跳转 | `TK_JMP`, `TK_JMPE`, `TK_JMPN` |
| 调用 | `TK_CALL`, `TK_EXIT` |
| 栈操作 | `TK_SETSP`, `TK_ADDBP`, `TK_SUBBP` |
| 指针 | `TK_PTR`, `TK_IPTR`, `TK_LPTR` |

## 编译器内部结构

### 核心数据结构

```c
// 变量结构
struct svar {
    int type;           // 类型编码
    int bytes;          // 字节数
    int addr;           // 地址
    int func_id;        // 所属函数
    int param[10];      // 参数信息
    char name[32];      // 变量名
};

// 结构体定义
struct sstruct {
    struct svar member[32];
    int bytes;
    int members;
    char name[32];
};

// typedef 类型别名
struct stype {
    char name[32];
    int base_type;      // XCHAR, XINT, XLONG 等
    int ptr_level;      // 指针级别
    int struct_idx;     // struct 索引
};
```

### 类型编码规则

- `type >= 0x100` 表示结构类型
- `param[0] == 0` 表示普通变量
- `param[0] >= 0x100` 表示外部函数
- `param[0] < 0x100 && param[0] > 0` 表示数组

### 编译流程

1. **预处理** (`cpre.c`) - 处理 `#include`, `#define`, 条件编译
2. **词法分析** (`clex.c`) - 生成 token 流
3. **语法分析** (`cexp.c`, `cdecl.c`) - 构建语法树
4. **代码生成** - 输出字节码

## 开发约定

### 代码风格

- C 语言标准：主要兼容 C89/C90
- 缩进：4 空格
- 命名：snake_case 用于函数和变量

### 跨平台支持

```c
// 平台检测宏
#ifdef _WIN32
    // Windows 特定代码
#else
    // Linux/macOS 代码
#endif

// 平台源文件
platform_win.c      // Windows 实现
platform_posix.c    // POSIX 实现
```

### 添加新系统函数

1. 在 `comm.h` 中添加 `TK_xxx` 枚举值
2. 在 `cmain.c` 的 `sys_func()` 中注册函数名
3. 在虚拟机 (`lava.c`) 中实现字节码处理
4. 在 `docs/语法参考.md` 中添加文档

## 键盘映射

| 游戏按键 | 键盘按键 |
|----------|----------|
| 方向键 | ↑ ↓ ← → |
| A | L 或 Space |
| B | K 或 Left Ctrl |
| X | P 或 Left Shift |
| Y | O 或 Left Alt |
| L1 | Tab 或 PageUp |
| R1 | Backspace 或 PageDown |
| Select | 5 或 Right Ctrl |
| Start | 6 或 Enter |
| 退出 | ESC 或 Select+Start |

## 依赖项

- **编译时**: GCC 或 Clang, Make
- **运行时**: 
  - SDL1 (lvm1)
  - SDL2 (lvm2)

## 相关文档

- `docs/语法参考.md` - LavaX 语言完整参考
- `docs/指针.md` - 指针使用详解
- `docs/引用.md` - 引用机制说明
- `docs/编译器内部数据结构.md` - 编译器实现细节
- `GRAPHICS_PROGRESS.md` - 图形系统开发进度
- `LVM_DEBUG_GUIDE.md` - 虚拟机调试指南


## 原生编译支持

LavaX 支持使用标准 GCC 将源码编译为原生可执行文件。这通过包含 `common/lava_rt_native.h` 实现，该头文件提供了与 LavaX 语法兼容的宏定义和运行时桥接。

```bash
# 原生编译示例
gcc source.c -o output -I./common -L. -llava-rt `pkg-config --libs sdl2`
```

## Windows/MSYS2 开发注意事项

### 使用 PowerShell Get-Content 注意的地方

**使用 `Get-Content` 命令读取文本文件！**

PowerShell 的 `Get-Content` 默认使用 GBK 编码，会导致 UTF-8 文件显示乱码。
