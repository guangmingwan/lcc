# configure 配置脚本使用说明

## 快速开始

```bash
# 1. 配置
./configure

# 2. 编译
make

# 3. 安装 (可选)
sudo make install
```

## 配置选项

| 选项 | 说明 | 默认值 |
|------|------|--------|
| `--help` | 显示帮助信息 | - |
| `--prefix=DIR` | 指定安装目录 | `/usr/local` |
| `--debug` | 启用调试模式 | no |
| `--cc=COMPILER` | 指定 C 编译器 | 自动检测 |
| `--cflags=FLAGS` | 指定额外的 C 编译器标志 | - |
| `--ldflags=FLAGS` | 指定额外的链接器标志 | - |
| `--disable-sdl` | 禁用 SDL 图形支持 | no |
| `--disable-graphics` | 禁用图形模块 | no |
| `--enable-static` | 启用静态链接 | no |

## 使用示例

### 标准安装到自定义目录

```bash
./configure --prefix=/opt/lavac
make
sudo make install
```

### 编译调试版本

```bash
./configure --debug
make debug
```

### 使用 clang 编译器

```bash
./configure --cc=clang
make
```

### 禁用 SDL 支持（纯命令行版本）

```bash
./configure --disable-sdl
make
```

## 生成的文件

配置完成后会生成以下文件：

- **Makefile.config** - 包含配置信息的 Makefile 片段
- **config.status** - 显示当前配置信息

## 编译目标

| 目标 | 说明 |
|------|------|
| `make` | 编译发布版本（默认） |
| `make debug` | 编译调试版本 |
| `make clean` | 清理编译产物 |
| `make install` | 安装到指定目录 |
| `make uninstall` | 从安装目录卸载 |
| `make test` | 编译并运行单元测试 |
| `make interpreter` | 编译 LAV 字节码解释器 |
| `make lvm2` | 编译 lavaVM 虚拟机 |

## 依赖项

### 必需依赖

- GCC 或 Clang
- Make
- libm (数学库)
- pkg-config

### 可选依赖

- SDL 或 SDL2 (用于图形支持)

### 安装依赖 (Ubuntu/Debian)

```bash
# 基本编译工具
sudo apt install build-essential

# SDL 图形库 (二选一)
sudo apt install libsdl-dev      # SDL1
sudo apt install libsdl2-dev     # SDL2
```

## 故障排除

### 问题：找不到 SDL 库

```bash
# Ubuntu/Debian
sudo apt install libsdl1.2-dev

# 或者使用 SDL2
sudo apt install libsdl2-dev
```

### 问题：pkg-config 未安装

```bash
# Ubuntu/Debian
sudo apt install pkg-config

# CentOS/Fedora
sudo dnf install pkg-config
```

### 问题：编译器未找到

```bash
# Ubuntu/Debian - 使用 GCC
sudo apt install gcc

# 或者使用 Clang
sudo apt install clang
```

## 查看配置信息

```bash
# 查看当前配置
./config.status

# 查看 Makefile.config
cat Makefile.config
```

## 交叉编译

如需交叉编译到其他平台，可以指定编译器和标志：

```bash
# 示例：32 位系统
./configure --cc=gcc -m32

# 示例：ARM 平台
./configure --cc=arm-linux-gnueabihf-gcc --prefix=/opt/arm
```
