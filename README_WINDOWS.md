# Windows 平台编译说明

本文档介绍如何在 Windows 平台上编译 LavaX C Compiler。

## 系统要求

- Windows 10 或更高版本（或使用 UCRT 运行时的 Windows 7/8.1）
- MinGW-w64 或 MSYS2 环境
- GCC 编译器（推荐 9.0 或更高版本）

## 安装依赖

### 方法 1：使用 MSYS2（推荐）

1. 下载并安装 MSYS2：https://www.msys2.org/

2. 打开 MSYS2 UCRT64 环境，安装必要的包：
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc
   pacman -S mingw-w64-ucrt-x86_64-SDL
   pacman -S mingw-w64-ucrt-x86_64-SDL2
   ```

### 方法 2：使用 MinGW-w64

1. 从 https://www.mingw-w64.org/ 下载并安装 MinGW-w64
2. 将 MinGW 的 bin 目录添加到系统 PATH 环境变量

## 编译方法

### 方法 A：使用批处理脚本（推荐）

```cmd
build.bat          REM 编译发布版本（自动使用 UCRT64，无 MSYS2 依赖）
build.bat debug    REM 编译调试版本
build.bat clean    REM 清理编译产物
build.bat lvm2     REM 编译 lvm2 虚拟机
```

### 方法 B：使用 MSYS2/MinGW shell

**使用 UCRT64 编译（推荐，无 MSYS2 依赖）：**
```bash
make UCRT64=1       # 编译 lc.exe（无 msys-2.0.dll 依赖）
make UCRT64=1 all   # 编译所有组件
```

**或使用 mingw32-make：**
```bash
mingw32-make clean    # 清理
mingw32-make all      # 编译所有组件（可能依赖 msys-2.0.dll）
```

或只编译主编译器：
```bash
mingw32-make lc.exe
```

## 编译产物

- `lc.exe` - LavaX C 编译器主程序（UCRT64 编译无额外依赖）
- `lavaPP/lpp.exe` - LavaX 预处理器
- `lavaVM/lvm2.exe` - LavaX 虚拟机（需要 SDL2）

## DLL 依赖说明

### UCRT64 编译（推荐）
使用 UCRT64 工具链编译的 `lc.exe` 只依赖 Windows 系统 DLL：
- `ucrtbase.dll` - Universal C Runtime（Windows 10+ 自带）
- `KERNEL32.DLL` - Windows 核心库

**无需任何额外的 DLL 文件！**

### MSYS2 编译（不推荐）
使用 MSYS2 环境编译会依赖 `msys-2.0.dll`，需要一起分发。

## 使用方法

### 编译 C 程序

```cmd
lc.exe source.c -o output.lav
```

### 运行 LAV 程序

```cmd
lavaVM\lvm2.exe program.lav
```

## 平台兼容性说明

### 新增文件

- `platform_win.c` - Windows 平台适配层
- `build.bat` - Windows 批处理构建脚本

### 修改文件

- `Makefile` - 添加 Windows 平台支持
- `platform.h` - 统一跨平台 API

### 跨平台特性

| 功能 | Windows | Linux/POSIX |
|------|---------|-------------|
| 编译器 | MinGW GCC | GCC/Clang |
| 路径分隔符 | `\` | `/` |
| 字符串编码 | GBK (printf 输出) | UTF-8 |
| 图形支持 | SDL2 | SDL1/SDL2 |

## 常见问题

### 1. 找不到 gcc 命令

确保已正确安装 MinGW 或 MSYS2，并将其 bin 目录添加到 PATH 环境变量。

### 2. 编译 lvm2 时缺少 SDL 头文件

安装 SDL2 开发库：
```bash
pacman -S mingw-w64-ucrt-x86_64-SDL2
```

### 3. 链接时找不到符号

确保所有源文件都使用相同的编译选项，特别是 `-D_WIN32` 宏。

### 4. 中文输出乱码

Windows 版本会自动将 UTF-8 转换为 GBK 编码。如果仍然出现乱码，请尝试：
- 更改控制台代码页：`chcp 65001`
- 使用支持 UTF-8 的终端

## 开发者说明

### 添加新的平台相关代码

1. 在 `platform.h` 中声明跨平台 API
2. 在 `platform_win.c` 中实现 Windows 版本
3. 在 `platform_posix.c` 中实现 POSIX 版本

### 编译选项

- `-D_WIN32` - 启用 Windows 平台代码
- `-D_LINUX` - 启用 Linux 平台代码
- `-DDEBUG` - 启用调试模式
- `-DUSE_SDL` - 启用 SDL 图形支持

## 历史版本

- 3.5 - 初始 Windows 支持版本
- 3.5+ - 改进的跨平台兼容性

## 技术支持

如有问题，请参考项目文档或提交 Issue。
