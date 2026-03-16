#!/bin/bash
#
# build.sh - LavaX C Compiler 构建脚本 (Linux/POSIX/MinGW)
#
# 使用方法:
#   ./build.sh          - 编译发布版本
#   ./build.sh debug    - 编译调试版本
#   ./build.sh clean    - 清理
#

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

echo "========================================"
echo "  LavaX C Compiler Build Script"
echo "  Cross-Platform Version"
echo "========================================"
echo ""

# 检测操作系统
UNAME_S=$(uname -s 2>/dev/null || echo "Unknown")
echo "检测操作系统：$UNAME_S"

case "$UNAME_S" in
    Linux)
        echo "平台：Linux"
        ;;
    Darwin)
        echo "平台：macOS"
        ;;
    FreeBSD)
        echo "平台：FreeBSD"
        ;;
    MINGW*|MSYS*|CYGWIN*)
        echo "平台：Windows (MinGW/MSYS2)"
        ;;
    *)
        echo "警告：未知平台，尝试继续编译..."
        ;;
esac

# 检测编译器
if command -v gcc &> /dev/null; then
    CC=gcc
    echo "使用编译器：gcc"
elif command -v clang &> /dev/null; then
    CC=clang
    echo "使用编译器：clang"
else
    echo "错误：未找到 gcc 或 clang"
    exit 1
fi

echo ""

# 处理命令行参数
case "${1:-all}" in
    clean)
        echo "执行清理..."
        make clean
        echo "清理完成"
        ;;
    debug)
        echo "编译调试版本..."
        make debug
        if [ -f lc_debug ]; then
            echo ""
            echo "========================================"
            echo "  调试版本编译成功：./lc_debug"
            echo "========================================"
        fi
        ;;
    lvm2)
        echo "编译 lvm2 (LavaX 虚拟机)..."
        cd lavaVM && make clean && make
        if [ -f lvm2 ]; then
            echo ""
            echo "========================================"
            echo "  编译成功：./lvm2"
            echo "========================================"
            echo ""
            echo "使用方法:"
            echo "  ./lvm2 <lav_program|directory>"
            echo ""
        fi
        ;;
    all|*)
        echo "编译发布版本..."
        make all
        if [ -f lc ]; then
            echo ""
            echo "========================================"
            echo "  编译成功：./lc"
            echo "========================================"
            echo ""
            echo "使用方法:"
            echo "  ./lc source.c [options]"
            echo ""
            echo "选项:"
            echo "  -o output    指定输出文件"
            echo "  -d           调试模式"
            echo ""
        fi
        ;;
esac
