#!/bin/bash
#
# LavaX 交叉编译脚本
# 支持: linux-arm64, win-x64 (UCRT64)
#
# 使用方法:
#   ./scripts/cross-build.sh linux-arm64    # 编译 ARM64 Linux
#   ./scripts/cross-build.sh win-x64        # 编译 Windows x64 (UCRT64)
#   ./scripts/cross-build.sh all            # 编译所有平台
#

set -e

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 项目根目录
PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${PROJECT_ROOT}/build-cross"
NPM_BINARIES="${PROJECT_ROOT}/npm/binaries"

# SDL 版本
SDL1_VERSION="1.2.15"
SDL2_VERSION="2.28.5"

# 打印函数
info() { echo -e "${BLUE}[INFO]${NC} $1"; }
success() { echo -e "${GREEN}[OK]${NC} $1"; }
warn() { echo -e "${YELLOW}[WARN]${NC} $1"; }
error() { echo -e "${RED}[ERROR]${NC} $1"; exit 1; }

# 检查命令是否存在
check_cmd() {
    if ! command -v "$1" &> /dev/null; then
        error "命令 '$1' 未找到，请先安装"
    fi
}

# 下载文件
download_file() {
    local url="$1"
    local output="$2"
    if [ -f "$output" ]; then
        info "文件已存在: $output"
        return 0
    fi
    info "下载: $url"
    wget -q --show-progress -O "$output" "$url" || curl -L -o "$output" "$url"
}

# 准备 Windows SDL 开发库
prepare_windows_sdl() {
    local sdl_dir="${BUILD_DIR}/sdl-windows"
    mkdir -p "$sdl_dir"
    
    # SDL1 开发库 (32位)
    local sdl1_dev="${sdl_dir}/SDL-devel-${SDL1_VERSION}-mingw32.tar.gz"
    if [ ! -d "${sdl_dir}/SDL-${SDL1_VERSION}" ]; then
        download_file "https://www.libsdl.org/release/SDL-devel-${SDL1_VERSION}-mingw32.tar.gz" "$sdl1_dev"
        tar -xzf "$sdl1_dev" -C "$sdl_dir"
    fi
    
    # SDL2 开发库 (64位)
    local sdl2_dev="${sdl_dir}/SDL2-devel-${SDL2_VERSION}-mingw.tar.gz"
    if [ ! -d "${sdl_dir}/SDL2-${SDL2_VERSION}" ]; then
        download_file "https://www.libsdl.org/release/SDL2-devel-${SDL2_VERSION}-mingw.tar.gz" "$sdl2_dev"
        tar -xzf "$sdl2_dev" -C "$sdl_dir"
    fi
    
    SDL1_WIN_DIR="${sdl_dir}/SDL-${SDL1_VERSION}"
    SDL2_WIN_DIR="${sdl_dir}/SDL2-${SDL2_VERSION}"
    
    success "Windows SDL 开发库准备完成"
}

# 编译 Windows x64 (UCRT64)
build_win_x64() {
    info "========== 构建 Windows x64 (UCRT64) =========="
    
    check_cmd x86_64-w64-mingw32-gcc
    check_cmd i686-w64-mingw32-gcc
    
    # 准备 SDL
    prepare_windows_sdl
    
    local target_dir="${NPM_BINARIES}/win-x64"
    mkdir -p "$target_dir"
    mkdir -p "${BUILD_DIR}"
    
    # ============================================================
    # 编译 lc.exe (编译器核心) - 64位静态链接
    # ============================================================
    info "编译 lc.exe (64位)..."
    cd "${PROJECT_ROOT}/lavaCC"
    
    local CC="x86_64-w64-mingw32-gcc"
    local CFLAGS="-Wall -O2 -D_WIN32 -D_UCRT"
    local LDFLAGS="-lws2_32 -static"
    
    rm -f ${BUILD_DIR}/lc_*.o
    
    # 编译源文件
    for src in main.c pre.c lex.c exp.c decl.c error.c; do
        if [ -f "$src" ]; then
            $CC $CFLAGS -I../common -I../lavaPP -c "$src" -o "${BUILD_DIR}/lc_${src%.c}.o"
        fi
    done
    
    # 编译 utf8gb.c
    $CC $CFLAGS -c "${PROJECT_ROOT}/lavaVM/utf8gb.c" -o "${BUILD_DIR}/lc_utf8gb.o"
    
    # 编译 platform_win.c
    $CC $CFLAGS -c "${PROJECT_ROOT}/common/platform_win.c" -o "${BUILD_DIR}/lc_platform.o"
    
    # 链接 lc.exe
    $CC ${BUILD_DIR}/lc_*.o -o "${target_dir}/lc.exe" $LDFLAGS -lm
    success "lc.exe 编译完成 ($(du -h ${target_dir}/lc.exe | cut -f1))"
    
    # ============================================================
    # 编译 lvm2.exe (SDL2 虚拟机) - 64位静态链接
    # ============================================================
    info "编译 lvm2.exe (SDL2, 64位)..."
    cd "${PROJECT_ROOT}/lavaVM"
    
    local SDL2_INCLUDE="${SDL2_WIN_DIR}/x86_64-w64-mingw32/include"
    local SDL2_LIB="${SDL2_WIN_DIR}/x86_64-w64-mingw32/lib"
    local CFLAGS="-Wall -O2 -D_WIN32 -D_UCRT -DUSE_SDL -I../common -I${SDL2_INCLUDE} -I${SDL2_INCLUDE}/SDL2"
    local LDFLAGS="-L${SDL2_LIB} -lmingw32 -lSDL2main -lSDL2 -lgdi32 -luser32 -lws2_32 -lsetupapi -lole32 -loleaut32 -luuid -lwinmm -limm32 -lversion -ldinput8 -lshell32 -static -lm"
    
    rm -f ${BUILD_DIR}/lvm2_*.o
    
    # 编译源文件
    for src in main.c lava.c graph_vw.c lcd.c font.c file.c hardware.c utf8gb.c gui.c myctype.c pinyin.c py2gb.c; do
        if [ -f "$src" ]; then
            $CC $CFLAGS -c "$src" -o "${BUILD_DIR}/lvm2_${src%.c}.o" 2>/dev/null || true
        fi
    done
    
    # 编译 platform_win.c
    $CC $CFLAGS -c "${PROJECT_ROOT}/common/platform_win.c" -o "${BUILD_DIR}/lvm2_platform.o"
    
    # 链接 lvm2.exe
    $CC ${BUILD_DIR}/lvm2_*.o -o "${target_dir}/lvm2.exe" $LDFLAGS
    success "lvm2.exe 编译完成 ($(du -h ${target_dir}/lvm2.exe | cut -f1))"
    
    # ============================================================
    # 编译 lvm1.exe (SDL1 虚拟机) - 32位动态链接
    # ============================================================
    info "编译 lvm1.exe (SDL1, 32位)..."
    cd "${PROJECT_ROOT}/lavaInterpreter"
    
    local CC32="i686-w64-mingw32-gcc"
    local SDL1_INCLUDE="${SDL1_WIN_DIR}/include"
    local SDL1_LIB="${SDL1_WIN_DIR}/lib"
    local CFLAGS="-Wall -O2 -D_WIN32 -D_UCRT -DUSE_SDL -I../common -I${SDL1_INCLUDE} -I../lavaVM -Dmain=SDL_main"
    
    rm -f ${BUILD_DIR}/lvm1_*.o
    
    # 编译源文件
    $CC32 $CFLAGS -c lav_interpreter.c -o "${BUILD_DIR}/lvm1_lav_interpreter.o"
    for src in graph_vw.c lcd.c font.c; do
        if [ -f "$src" ]; then
            $CC32 -Wall -O2 -D_WIN32 -D_UCRT -DUSE_SDL -I../common -I${SDL1_INCLUDE} -I../lavaVM \
                -c "$src" -o "${BUILD_DIR}/lvm1_${src%.c}.o"
        fi
    done
    $CC32 $CFLAGS -c ../lavaRuntime/utf8gb.c -o "${BUILD_DIR}/lvm1_utf8gb.o"
    $CC32 $CFLAGS -c ../lavaVM/font.c -o "${BUILD_DIR}/lvm1_font_vm.o"
    $CC32 $CFLAGS -c ../common/platform_win.c -o "${BUILD_DIR}/lvm1_platform.o"
    
    # 链接 lvm1.exe (注意链接顺序)
    $CC32 ${BUILD_DIR}/lvm1_*.o \
        -lmingw32 \
        "${SDL1_LIB}/libSDLmain.a" \
        "${SDL1_LIB}/libSDL.dll.a" \
        -lgdi32 -luser32 -lws2_32 -lole32 -loleaut32 -luuid -lwinmm -lm \
        -o "${target_dir}/lvm1.exe"
    
    # 复制 SDL1 DLL
    cp -f "${SDL1_WIN_DIR}/bin/SDL.dll" "${target_dir}/"
    
    success "lvm1.exe 编译完成 ($(du -h ${target_dir}/lvm1.exe | cut -f1))"
    
    # ============================================================
    # 编译 lpp.exe (预处理器) - 暂时保留现有版本
    # ============================================================
    if [ ! -f "${target_dir}/lpp.exe" ]; then
        warn "lpp.exe 未编译，请在 Windows 上原生编译或使用现有版本"
    fi
    
    cd "$PROJECT_ROOT"
    success "Windows x64 构建完成: ${target_dir}"
    
    echo ""
    info "编译结果:"
    ls -la "${target_dir}/"/*.exe 2>/dev/null
}

# 编译 Linux ARM64
build_linux_arm64() {
    info "========== 构建 Linux ARM64 =========="
    
    # 检查交叉编译工具链
    if ! command -v aarch64-linux-gnu-gcc &> /dev/null; then
        warn "aarch64-linux-gnu-gcc 未安装"
        info "正在安装 gcc-aarch64-linux-gnu..."
        sudo apt-get update
        sudo apt-get install -y gcc-aarch64-linux-gnu g++-aarch64-linux-gnu
    fi
    
    check_cmd aarch64-linux-gnu-gcc
    
    local target_dir="${NPM_BINARIES}/linux-arm64"
    mkdir -p "$target_dir"
    mkdir -p "${BUILD_DIR}"
    
    local CC="aarch64-linux-gnu-gcc"
    local CFLAGS="-Wall -O2 -D_LINUX"
    
    # ============================================================
    # 编译 lc (ARM64) - 静态链接
    # ============================================================
    info "编译 lc (ARM64)..."
    cd "${PROJECT_ROOT}/lavaCC"
    
    rm -f ${BUILD_DIR}/arm64_lc_*.o
    
    # 编译源文件
    for src in main.c pre.c lex.c exp.c decl.c error.c; do
        if [ -f "$src" ]; then
            $CC $CFLAGS -I../common -I../lavaPP -c "$src" -o "${BUILD_DIR}/arm64_lc_${src%.c}.o"
        fi
    done
    
    # 编译 utf8gb.c
    $CC $CFLAGS -c "${PROJECT_ROOT}/lavaVM/utf8gb.c" -o "${BUILD_DIR}/arm64_lc_utf8gb.o"
    
    # 编译 platform_posix.c
    $CC $CFLAGS -c "${PROJECT_ROOT}/common/platform_posix.c" -o "${BUILD_DIR}/arm64_lc_platform.o"
    
    # 链接 lc
    $CC ${BUILD_DIR}/arm64_lc_*.o -o "${target_dir}/lc" -static -lm
    success "lc (ARM64) 编译完成"
    
    # ============================================================
    # lvm1/lvm2 需要 ARM64 SDL 库
    # ============================================================
    info "检查 ARM64 SDL 库..."
    
    # 检查是否有 ARM64 SDL 库
    if dpkg -l | grep -q "libsdl2-dev:arm64"; then
        info "检测到 ARM64 SDL2 库，编译 lvm2..."

        cd "${PROJECT_ROOT}/lavaVM"
        rm -f ${BUILD_DIR}/arm64_lvm2_*.o

        # 添加 arm64 SDL2 头文件路径（SDL2 的头文件在 /usr/include/SDL2）
        local SDL_CFLAGS="-I/usr/include/SDL2"
        
        for src in main.c lava.c graph_vw.c lcd.c font.c file.c hardware.c utf8gb.c gui.c myctype.c pinyin.c py2gb.c; do
            if [ -f "$src" ]; then
                $CC $CFLAGS $SDL_CFLAGS -DUSE_SDL -I../common -c "$src" -o "${BUILD_DIR}/arm64_lvm2_${src%.c}.o"
            fi
        done
        $CC $CFLAGS -c "${PROJECT_ROOT}/common/platform_posix.c" -o "${BUILD_DIR}/arm64_lvm2_platform.o"
        $CC ${BUILD_DIR}/arm64_lvm2_*.o -o "${target_dir}/lvm2" -lSDL2 -lm
        success "lvm2 (ARM64) 编译完成"
    else
        warn "未检测到 ARM64 SDL 库，跳过 lvm1/lvm2 编译"
        info "安装 ARM64 SDL 库:"
        echo "  sudo dpkg --add-architecture arm64"
        echo "  sudo apt-get update"
        echo "  sudo apt-get install libsdl1.2-dev:arm64 libsdl2-dev:arm64"
    fi
    
    cd "$PROJECT_ROOT"
    success "Linux ARM64 构建完成: ${target_dir}"
    
    echo ""
    info "编译结果:"
    ls -la "${target_dir}/" 2>/dev/null
}

# 显示帮助
show_help() {
    echo "LavaX 交叉编译脚本"
    echo ""
    echo "用法: $0 <目标平台>"
    echo ""
    echo "目标平台:"
    echo "  linux-arm64  编译 Linux ARM64 版本"
    echo "  win-x64      编译 Windows x64 版本 (UCRT64)"
    echo "  all          编译所有平台"
    echo ""
    echo "依赖:"
    echo "  win-x64:     x86_64-w64-mingw32-gcc, i686-w64-mingw32-gcc"
    echo "  linux-arm64: aarch64-linux-gnu-gcc"
    echo ""
    echo "示例:"
    echo "  $0 win-x64"
    echo "  $0 all"
}

# 主函数
main() {
    local target="${1:-help}"
    
    echo "============================================"
    echo "  LavaX 交叉编译脚本"
    echo "============================================"
    echo ""
    
    # 创建构建目录
    mkdir -p "$BUILD_DIR"
    
    case "$target" in
        linux-arm64)
            build_linux_arm64
            ;;
        win-x64)
            build_win_x64
            ;;
        all)
            build_win_x64
            echo ""
            build_linux_arm64
            ;;
        help|--help|-h)
            show_help
            ;;
        *)
            error "未知目标: $target"
            show_help
            exit 1
            ;;
    esac
    
    echo ""
    success "============================================"
    success "  构建完成!"
    success "============================================"
    echo ""
    echo "输出目录:"
    echo "  ${NPM_BINARIES}/win-x64/"
    echo "  ${NPM_BINARIES}/linux-arm64/"
    echo ""
    echo "发布到 npm:"
    echo "  cd npm && npm publish"
}

main "$@"