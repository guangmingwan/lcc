# LavaX C 编译器

LavaX C 编译器是一个将 C 语言编译为自定义 .lav 字节码的编译器，支持 Windows 和 Linux/POSIX 平台。

**注意：** 本项目源代码采用 UTF-8 编码，在 Linux 下可正确显示中文输出。Windows 命令行需要使用 UTF-8 代码页 (chcp 65001)。

## 目录

- [特性](#特性)
- [目录结构](#目录结构)
- [编译方法](#编译方法)
- [使用方法](#使用方法)
- [预处理器指令](#预处理器指令)
- [系统函数](#系统函数)
- [注意事项](#注意事项)

---

## 特性

- 支持标准 C 语法（子集）
- 支持结构体、数组、指针
- 支持预处理指令（#define, #include, #ifdef, #ifndef, #if, #else, #endif）
- 支持调试信息生成
- 跨平台支持（Windows / Linux / POSIX）

---

## 目录结构

```
/workspace/
├── platform.h                # 平台抽象层头文件
├── platform_posix.c          # POSIX 平台实现
├── Makefile                  # GNU Make 构建文件
├── build.sh                  # Linux 构建脚本
│
├── cmain.c                   # 主程序入口
├── cpre.c                    # 预处理器
├── clex.c                    # 词法分析器
├── cexp.c                    # 表达式处理
├── cdecl.c                   # 声明处理
├── cerror.c                  # 错误处理
├── comm.h                    # 公共头文件
├── code.h                    # 操作码定义
│
├── lav_interpreter.c         # Lava 解释器
├── lav_interpreter_debug     # Lava 解释器调试版本
├── LAV_INTERPRETER_TODO.md   # 解释器待办事项
│
├── lc.dsp                    # Visual C++ 6.0 项目文件
├── lc.dsw                    # Visual C++ 6.0 工作区文件
├── lavac.dsp                 # Visual C++ 6.0 项目文件
├── lavac.dsw                 # Visual C++ 6.0 工作区文件
│
├── Release/                  # Windows 发布输出目录
│   ├── LAVA编译器升级文件.rar
│   ├── Lava-编译.bat
│   ├── lavax.ini
│   └── 关联lav文件 - 右键管理员运行.bat
│   └── 变参函数demo/         # 变参函数示例
│   └── 多任务demo/           # 多任务示例
│
├── scripts/                  # 脚本目录
│   └── 复制 lc.bat
│
├── docs/                     # 文档目录
│   ├── LavaX的自由思想.md
│   ├── 引用.md
│   ├── 指针.md
│   ├── 编译器内部数据结构.md
│   ├── 编译器的限制.md
│   └── 语法参考.md
│
├── games/                    # 游戏示例
│   ├── mt多任务.c
│   └── 博士失踪记.c
│
├── test/                     # 测试文件
│   ├── my_macros.h
│   ├── pt.h
│   └── test_*.c              # 各种测试用例
│
├── blog.txt
├── check_values.c
├── check_values
├── gen_poster.py
└── test_game_screenshot.png
```

---

## 编译方法

### Linux / POSIX 系统

**方法 1：使用构建脚本（推荐）**

```bash
chmod +x build.sh
./build.sh           # 编译发布版本
./build.sh debug     # 编译调试版本
./build.sh clean     # 清理编译产物
```

**方法 2：直接使用 Make**

```bash
make                 # 编译发布版本
make debug           # 编译调试版本
make clean           # 清理
make install         # 安装到 /usr/local/bin
make uninstall       # 卸载
```

**编译依赖：**
- gcc 或 clang
- GNU Make
- 标准 C 库

**可选依赖（用于图形功能）：**
- SDL1 开发库（`libsdl1.2-dev`）

**安装依赖（Debian/Ubuntu）：**
```bash
apt-get update
apt-get install build-essential libsdl1.2-dev
```

**安装依赖（CentOS/RHEL）：**
```bash
yum groupinstall "Development Tools"
yum install SDL-devel
```

**支持的平台：**
- Linux
- macOS (Darwin)
- FreeBSD
- Windows (MinGW/MSYS2/Cygwin)

### Windows 系统

**方法 1：使用 MinGW/MSYS2（推荐）**

在 MSYS2 或 MinGW 终端中：

```bash
./build.sh
```

这将生成 Windows 原生可执行文件，无需额外依赖。

**方法 2：使用 Visual C++ 6.0**

1. 打开 `lc.dsw` 工作区文件
2. 选择 Build → Build lc.exe
3. 可执行文件生成在 `Debug/` 或 `Release/` 目录

**方法 3：使用批处理脚本**

```bat
复制 lc.bat
```

---

## 使用方法

### 基本语法

```bash
./lc 源文件.c [选项]
```

### 命令行选项

| 选项 | 说明 |
|------|------|
| `-o <文件>` | 指定输出文件名（默认为同名的 .lav 文件） |
| `-d` | 启用调试模式 |

### 示例

```bash
# 编译 test.c，生成 test.lav
./lc test.c

# 指定输出文件名
./lc test.c -o output.lav

# 启用调试模式
./lc -d test.c
```

---

## 预处理器指令

LavaX 编译器支持以下预处理器指令：

### 宏定义

```c
#define MAX_VALUE 100
#define NULL 0
#define TRUE -1
#define FALSE 0
```

### 条件编译

```c
#ifdef DEBUG
    // 调试代码
#endif

#ifndef RELEASE
    // 非发布版本代码
#endif

#if defined(LINUX)
    // Linux 特定代码
#endif
```

### 文件包含

```c
#include "header.h"
#include <system.h>
```

### 特殊指令

| 指令 | 说明 |
|------|------|
| `#watch 变量名` | 添加调试监视变量 |
| `#loadall` | 将所有代码加载到 RAM |
| `#bigram` | 启用大内存模式（32 位） |
| `#width <值>` | 设置屏幕宽度 |
| `#height <值>` | 设置屏幕高度 |
| `#color <值>` | 设置颜色位数 |
| `#pen <值>` | 设置画笔类型 |
| `#autoscreen <值>` | 自动屏幕设置 |
| `#secret <值>` | 加密设置 |

---

## 系统函数

LavaX 提供以下内置系统函数：

### 输入输出

| 函数 | 说明 |
|------|------|
| `putchar(c)` | 输出字符 |
| `getchar()` | 输入字符 |
| `printf(fmt, ...)` | 格式化输出 |
| `strcpy(dest, src)` | 字符串复制 |
| `strlen(s)` | 字符串长度 |

### 图形显示

| 函数 | 说明 |
|------|------|
| `SetScreen(w, h, c)` | 设置屏幕参数 |
| `ClearScreen()` | 清屏 |
| `TextOut(x, y, s)` | 输出文本 |
| `Point(x, y, c)` | 画点 |
| `Line(x1, y1, x2, y2)` | 画线 |
| `Box(x, y, w, h)` | 画矩形 |
| `Circle(x, y, r)` | 画圆 |
| `Refresh()` | 刷新屏幕 |

### 内存操作

| 函数 | 说明 |
|------|------|
| `memset(p, v, n)` | 内存填充 |
| `memcpy(dst, src, n)` | 内存复制 |
| `memmove(dst, src, n)` | 内存移动 |

### 文件操作

| 函数 | 说明 |
|------|------|
| `fopen(name, mode)` | 打开文件 |
| `fclose(fp)` | 关闭文件 |
| `fread(buf, size, fp)` | 读取文件 |
| `fwrite(buf, size, fp)` | 写入文件 |
| `fseek(fp, pos, origin)` | 文件定位 |
| `ftell(fp)` | 获取位置 |
| `feof(fp)` | 文件结束检测 |

### 系统功能

| 函数 | 说明 |
|------|------|
| `exit(code)` | 退出程序 |
| `Delay(ms)` | 延时 |
| `Getms()` | 获取毫秒时间 |
| `rand()` | 随机数 |
| `srand(seed)` | 设置随机种子 |
| `abs(x)` | 绝对值 |

### 数学函数

| 函数 | 说明 |
|------|------|
| `sin(x)` | 正弦 |
| `cos(x)` | 余弦 |
| `sqrt(x)` | 平方根 |

---

## 注意事项

### 编译输出

编译成功后会生成两个可执行文件：

- **lc** - Lava C 编译器，将 C 代码编译为 .lav 字节码
- **lvm** - Lava 虚拟机，执行编译后的 .lav 字节码（支持 SDL2 图形）

### 编译警告说明

使用 gcc 编译时会出现一些警告，这些警告是原代码已有的问题，不影响功能：

- `-Wparentheses`: 赋值语句作为条件使用（如 `if (t=sys_func(...))`）
- `-Wpointer-sign`: 指针符号不匹配（`byte *` vs `char *`）
- `-Wunused-variable`: 未使用的变量
- `-Wmaybe-uninitialized`: 变量可能未初始化

这些警告不影响编译器的正常运行。如需消除警告，可以添加 `-Wno-` 选项禁用。

### 数据类型

| 类型 | 大小 | 说明 |
|------|------|------|
| `char` | 1 字节 | 字符型 |
| `int` | 2 字节 | 整型（16 位模式） |
| `long` | 4 字节 | 长整型 |
| `float` | 4 字节 | 浮点型 |
| `void` | - | 无类型 |

### 编译器限制

1. **嵌套层级**：switch 嵌套不超过 10 层
2. **case 数量**：每个 switch 最多 1023 个 case
3. **数组维度**：数组不超过 8 维
4. **结构体成员**：最多 32 个成员
5. **函数参数**：最多 10 个参数
6. **监视变量**：#watch 最多 16 个

### 已知问题

1. int*、long*、float* 指针的 +=、-=、++、-- 运算有限制
2. 结构体成员不能直接作为 char* 使用
3. void 函数不能作为函数指针参数

### 文件扩展名

| 扩展名 | 说明 |
|--------|------|
| `.c` | C 源文件 |
| `.lav` | 编译后的字节码文件 |
| `.out` | 预处理后的中间文件 |

---

## 版本历史

- **3.5** - 当前版本，支持 Linux/POSIX 跨平台编译
- 早期版本 - 仅支持 Windows

---

## 版权信息

```
LavaX 编译器 3.5
版权所有 (C) 2003-2006 LeeSoft
```

---

## 故障排除

### UTF-8 编码说明

本项目所有源代码文件均采用 UTF-8 编码。编译后的程序在输出中文时：

- **Linux/macOS**: 终端默认使用 UTF-8，可直接显示中文
- **Windows CMD**: 需要切换到 UTF-8 代码页：`chcp 65001`
- **Windows PowerShell**: 默认支持 UTF-8，无需额外设置

如果看到乱码，请检查：
1. 终端是否使用 UTF-8 编码
2. 字体是否支持中文字符

### Linux 编译错误

**问题：** `make: command not found` 或编译时缺少 SDL

**解决：** 安装 build-essential 和 SDL 开发库
```bash
# Debian/Ubuntu
apt-get update
apt-get install build-essential libsdl1.2-dev

# CentOS/RHEL
yum groupinstall "Development Tools"
yum install SDL-devel
```

**问题：** `readlink: invalid option`

**解决：** 确保使用 GNU coreutils

### 运行时错误

**问题：** 无法找到 cpp.exe

**解决：** 确保 cpp.exe 与 lc 在同一目录

---

## 联系与支持

如有问题或建议，请参考项目文档或联系维护者。
