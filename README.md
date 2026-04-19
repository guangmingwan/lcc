![LavaX Language Collection](desc.png)

# LC 的全称
LavaX Language Collection（LavaX语言套件）
目的是包含全功能的 LavaX 语言编译器，反编译器，虚拟机，以及 LPP 预处理器。
支持vscode配合gdb，在pc上单步调试，可以watch变量，查看内存，以及查看寄存器，断点模式下，可以查看backtrace和frame。
LavaX 是一个嵌入式 C 语言编译器和虚拟机系统，用于编译和运行 .lav 格式的 LavaX 程序。
在pc端，支持把.lav编译为汇编文件，再通过gcc链接成原生为可执行文件。

## 项目组成

- **lc** - LavaX 编译器，将 C 源码编译为 .lav 字节码
- **ldc** - LavaX 字节码反编译器，将 .lav 还原为可读指令清单
- **lpp** - LPP 预处理器（基于 tinycc 移植）
- **lvm2** - SDL2 版 LavaX 虚拟机（基于sdl2）
- **lvm1** - SDL1 版 LavaX 虚拟机（基于sdl1）

## LavaX 语言简介

### 历史背景

LavaX 语言是一种特别适合于手持计算设备（包括掌上电脑、电子词典等）的跨平台高级语言。

- **2003年9月**：LavaX 前身 LAVA 语言诞生，利用国庆月和业余时间完成基本架构和编译器设计
- **2003年10月12日**：文曲星上的 LAVA 虚拟机完成，同时发表了第一个 LAVA 程序《博士失踪记》
- **2004年9月**：支持16级灰度图形显示的 LAVA2 发表
- **LavaX 时代**：为保持语言持续稳定发展，将 LAVA 更名为 LavaX，在保持对 LAVA、LAVA2 兼容的基础上，增加了新特性

### 语言优点

| 优点 | 说明 |
|------|------|
| **跨平台** | 由源代码编译的 .lav 文件不做任何修改即可在任何有 LavaX 虚拟机的硬件平台上执行，无须再次编译 |
| **开发效率高** | 使用类C语言开发，效率远高于汇编。虚拟机的大部分与速度相关的代码都用汇编直接编写 |
| **更安全** | 只能运行虚拟机语言代码，目标机器代码不允许直接运行，避免了恶意代码和非法内存访问 |
| **易于维护移植** | 硬件或操作系统升级后，原有软件可以几乎原封不动直接运行 |

### 基准测试
🏆 主流运行时性能排行（CPU密集型 / 棋类搜索场景）
| 排名  | 运行时                           |    相对 C 性能 | 说明            |
| --- | ----------------------------- | ---------: | ------------- |
| 🥇  | 原生 C / C++                    |       100% | 基准            |
| 🥈  | Rust                          | 95% ~ 105% | 基本持平          |
| 🥉  | C# (.NET JIT)                 |  80% ~ 95% | 强 JIT + 内联优化  |
| 4   | Java (HotSpot JVM)            |  70% ~ 90% | 热身后很强         |
| 5   | Go                            |  60% ~ 85% | GC 有影响        |
| ⭐ 6 | **LavaX Virtual Machine** |   **≈58%** |    C 子集字节码 VM |
| 7   | LuaJIT                        |  50% ~ 90% | 波动大，强在热点      |
| 8   | WebAssembly (JIT/AOT)         |  45% ~ 70% | 浏览器/运行时相关     |
| 9   | PHP 8 JIT                     |  15% ~ 40% | 动态语言限制        |
| 10  | Python (CPython)              |   3% ~ 10% | 解释执行          |


## lc 编译器新功能

### 语法新特性

| 特性 | 说明 |
|------|------|
| `typedef` | 支持 typedef 类型定义 |
| `enum` | 支持枚举类型 |
| `#encoding utf8` | 支持 UTF-8 编码的源代码 |
| 局部变量任意位置定义 | 使用 `-a` 参数允许在代码任意位置定义局部变量（C99 风格） |
| 变参函数 | 支持可变参数函数 |
| 复杂宏定义 | 支持复杂宏定义 |
| `switch` 语句 | 支持 switch 分支语句 |
| 三目运算 | 支持 A ? B : C 三目运算符 |
| 彩色错误输出 | 支持彩色错误输出 |
| yield 语句 | 生成式函数指令，编译期协程支持 |
| 跨平台支持 | 同时支持win和linux 环境 |


### 数据类型

LavaX 提供以下数据类型：

| 类型 | 说明 | 范围 |
|------|------|------|
| `char` | 8位无符号整数 | 0～255 |
| `int` | 16位有符号整数 | -32768～32767 |
| `long` | 32位有符号整数 | -2147483648～2147483647 |
| `float` | 32位IEEE浮点数 | -3.4e38～3.4e38 |
| `addr` | 32位内存地址（long 别名） | 实际使用24位 |

**构造类型：**
- 数组：包括 char 数组、int 数组、long 数组、float 数组
- 结构体：支持复杂结构体定义

### 运算符和优先级

| 优先级 | 运算符 | 含义 |
|--------|--------|------|
| 1 | `()` `[]` `.` | 圆括号、下标、结构体成员 |
| 2 | `!` `~` `++` `--` `-` `(类型)` `*` `&` `sizeof` | 单目运算符 |
| 3 | `*` `/` `%` | 乘除求余 |
| 4 | `+` `-` | 加减 |
| 5 | `<<` `>>` | 移位 |
| 6 | `==` `!=` `>=` `<=` `>` `<` | 关系运算符 |
| 7 | `&` `\|` `^` | 按位运算 |
| 8 | `&&` `\|\|` | 逻辑运算 |
| 9 | `=` | 赋值 |

> ⚠️ **注意**：LavaX 的 `&&` 和 `||` **不截断**，即不管左边是真是假，右边一定会执行！

### 指针与引用

#### 指针

LavaX 没有专门的指针类型，但 `long` 或 `addr` 变量可以存储内存地址作为指针使用：

```c
int a;
addr b = &a;          // b 是指向 a 的指针
int value = (int *)b; // 从地址取 int 值（与 C 语言不同）
char ch = *b;         // (char *) 可简写为 *
```

LavaX 提供四种指针：`(char *)`, `(int *)`, `(long *)`, `(float *)`

#### 引用

LavaX 的引用与 C++ 不同，它是对数据结构的一个别名：

```c
int t;
int &a;           // 定义引用
&a = &t;          // 引用赋值（绑定到 t）
a = 5;            // 等价于 t = 5
```

引用可以指向简单变量、数组和结构，是 LavaX 语言的重要特色。

### 数组使用

**一维数组：**
```c
int g_nums[] = {1, 2, 3, 4, 5};  // 全局变量定义时初始化
int arr[5];                       // 局部变量定义后赋值
arr[0] = 1;
```

**二维数组：**
```c
int g_matrix[][3] = {1, 2, 3, 4, 5, 6};  // 全局变量
int arr[2][3];                            // 局部变量
arr[0][0] = 1;
arr[1][2] = 6;
```

> ⚠️ **限制**：不支持嵌套花括号初始化 `{{1,2},{3,4}}`；局部变量不能在定义时初始化。

### 编译器限制

| 限制项 | 默认值 |
|--------|--------|
| include 文件最大嵌套深度 | 16 |
| 标识符有效长度 | 31 字符 |
| 常量字符串最大长度 | 250 字符 |
| 预定义常量最大数量 | 1024 个 |
| 编译生成代码最大长度 | 2MB |

> 💡 **C89 约束**：局部变量应定义在 `{}` 内开始处（除非使用 `-a` 参数）。

### 预处理器

- **LPP 预处理器**：基于 tinycc 预处理器移植，替代 GNU cpp
- 支持 LavaX 特殊指令：`#width`, `#height`, `#color`, `#pen`, `#autoscreen`, `#watch`, `#secret`, `#loadall`, `#bigram`, `#encoding`

### 原生编译与 GDB 调试

LavaX 支持把 `.lav` 字节码编译为原生汇编代码，再通过 GCC 链接为可执行文件：

```bash
# 编译为原生可执行文件（带调试信息）
./lc source.c -native --emit-asm -o /tmp/output -g

# 使用 GDB 调试
gdb /tmp/output
```

**GDB 调试功能：**
- ✅ 断点设置（函数级、指令级）
- ✅ 单步执行（`stepi`, `nexti`）
- ✅ 查看寄存器（`info registers`）
- ✅ 查看内存（`x/s`, `x/20bx`）
- ✅ 查看调用栈（`backtrace`, `where`）
- ✅ 查看栈帧（`info frame`）

详见 [docs/GDB_调试联调指南.md](docs/GDB_调试联调指南.md)

## 图形系统

LavaX 提供完整的图形绘制 API，支持多种显示模式：

| 模式 | 说明 |
|------|------|
| 2 色 | 黑白/黑绿（文曲星风格） |
| 16 色 | 灰度模式 |
| 256 色 | 彩色模式 |

**核心图形 API：**
```c
void SetScreen(int mode);
void ClearScreen();
void Refresh();
void Point(int x, int y, int type);
void Line(int x0, int y0, int x1, int y1, int type);
void Box(int x0, int y0, int x1, int y1, int fill, int type);
void Circle(int x, int y, int r, int fill, int type);
void TextOut(int x, int y, addr str, int mode);
void SetGraphMode(int mode);
void SetFgColor(int color);
void SetBgColor(int color);
```

## 内置函数（部分）

LavaX 提供丰富的内置函数：

| 类别 | 函数示例 | 说明 |
|------|----------|------|
| **数学** | `abs(x)` | 求绝对值 |
| **图形** | `Box()`, `Circle()`, `Line()`, `TextOut()` | 图形绘制 |
| **三角函数** | `Cos(deg)`, `Sin(deg)` | 三角函数计算 |
| **文件** | `fopen()`, `fclose()`, `fread()`, `fwrite()`, `fseek()`, `ftell()` | 文件操作 |
| **系统** | `Delay(ms)`, `Beep()`, `exit(code)` | 系统控制 |
| **输入** | `getchar()`, `putchar(c)`, `CheckKey(key)` | 键盘输入 |
| **目录** | `ChDir(path)`, `FindFile(from, num, buf)` | 目录操作 |
| **程序** | `Exec(AppName, param, set)` | 运行其他程序 |
| **特效** | `Fade(bright)` | 淡入淡出特效 |
| **校验** | `Crc16(mem, len)` | CRC16 校验 |

完整函数列表请参考 [docs/语法参考.md](docs/语法参考.md)

### 编译器调试模式

- **调试模式**：使用 `-v` 参数显示详细调试信息

## 项目结构

```
Lc-linux/
├── configure, Makefile, build.sh          # 构建系统
├── common/                                # 共享模块
│   ├── ldb.c/h                           # 调试器模块
│   ├── platform.h                        # 平台抽象接口
│   ├── platform_win.c                    # Windows 平台实现
│   └── platform_posix.c                  # POSIX 平台实现
├── lavaCC/                                # LavaX 编译器
│   ├── main.c                            # 主程序入口
│   ├── pre.c                             # 预处理器
│   ├── lex.c                             # 词法分析
│   ├── exp.c                             # 表达式解析
│   ├── decl.c                            # 声明解析
│   ├── code.h, comm.h                    # 核心头文件
│   └── debug.c/h                         # 调试支持
├── lavaVM/                                # SDL2 虚拟机实现
│   ├── main.c                            # 主程序入口
│   ├── lava.c                            # 字节码解释器核心
│   ├── graph_vw.c/h                      # 图形库（VDC、绘图函数）
│   ├── lcd.c                             # 调色板、缩放算法
│   ├── font.c                            # 字体渲染
│   └── gui.c, file.c, hardware.c 等      # 其他模块
├── lavaInterpreter/                       # SDL1 虚拟机实现（兼容旧版）
├── lavaPP/                                # 预处理器（TinyCC 移植）
├── lavaRuntime/                           # 运行时库（原生编译支持）
├── lavaDecompiler/                        # 反编译器
├── test/                                  # 测试用例
├── docs/                                  # 文档
├── games/                                 # 示例游戏
└── LavaXOS/                               # 操作系统镜像
```

## 相关文档

- [docs/语法参考.md](docs/语法参考.md) - LavaX 语言完整参考
- [docs/指针.md](docs/指针.md) - 指针使用详解
- [docs/引用.md](docs/引用.md) - 引用机制说明
- [docs/数组的使用.md](docs/数组的使用.md) - 数组使用指南
- [docs/编译器内部数据结构.md](docs/编译器内部数据结构.md) - 编译器实现细节
- [docs/编译器的限制.md](docs/编译器的限制.md) - 编译器限制说明
- [docs/GDB_调试联调指南.md](docs/GDB_调试联调指南.md) - GDB 调试教程
- [GRAPHICS_PROGRESS.md](GRAPHICS_PROGRESS.md) - 图形系统开发进度
- [LVM_DEBUG_GUIDE.md](LVM_DEBUG_GUIDE.md) - 虚拟机调试指南


## 使用方法

### lc 编译器

```bash
# 基本编译
./lc source.c -o output.lav

# 允许任意位置定义局部变量
./lc source.c -o output.lav -a

# 显示调试信息
./lc source.c -o output.lav -v

# 显示帮助
./lc --help

### ldc 反编译器

```bash
./ldc program.lav
./ldc program.lav -o program.lasm
./ldc program.lav --pseudo-c
./ldc --help
```
```

### lvm2 虚拟机

```bash
# 打开指定的 .lav 文件
./lvm2 game.lav

# 打开目录（自动查找第一个 .lav 文件）
./lvm2 /path/to/games/

# 不带参数（加载默认 Shell）
./lvm2

# 显示帮助
./lvm2 --help
```

## 键盘控制映射

| 游戏按键 | 键盘按键 |
|---------|---------|
| **方向键** ||
| ↑ | ↑ (Up Arrow) |
| ↓ | ↓ (Down Arrow) |
| ← | ← (Left Arrow) |
| → | → (Right Arrow) |
| **游戏按钮** ||
| A | `L` 或 `Space` |
| B | `K` 或 `Left Ctrl` |
| X | `P` 或 `Left Shift` |
| Y | `O` 或 `Left Alt` |
| **肩键** ||
| L1 | `Tab` 或 `PageUp` |
| R1 | `Backspace` 或 `PageDown` |
| **系统按键** ||
| Select | `5` 或 `Right Ctrl` |
| Start | `6` 或 `Enter` |
| **特殊功能** ||
| 退出当前程序 | `Enter` (单独按下) 或 `ESC` |
| 退出虚拟机 | `Select` + `Start` 同时按下 |
| 切换网格显示 | `R1` + `Select` |
| 切换FPS显示 | `L1` + `Select` |

## 手柄支持

程序支持标准游戏手柄，按键映射会根据手柄类型自动适配（Xbox 布局或标准布局）。

## 显示模式

- **桌面分辨率 > 1024x600**：使用 640x480 窗口模式
- **桌面分辨率 ≤ 1024x600**：使用全屏模式

## 目录结构

```
LavaXOS/
├── System/
│   ├── ShellX.sys    # 默认 Shell 程序
│   └── Config.ini    # 配置文件
└── ...
```

## 许可证

GPLv3