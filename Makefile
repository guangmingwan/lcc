# Makefile for LavaX C Compiler (Cross-Platform: Linux/POSIX/Windows)
#
# 使用方法:
#   ./configure     - 配置编译选项 (Linux/macOS)
#   make            - 编译
#   make clean      - 清理
#   make debug      - 调试版本
#   make test       - 编译并运行单元测试
#
# Windows 使用方法:
#   mingw32-make    - 编译 (MinGW/MSYS2)
#   或使用 UCRT64:  make -f Makefile UCRT64=1
#

# 包含 configure 生成的配置文件 (如果存在)
-include Makefile.config

# 检测操作系统
ifeq ($(OS),Windows_NT)
    IS_WINDOWS = 1
else
    UNAME_S := $(shell uname -s 2>/dev/null)
    ifeq ($(findstring MINGW,$(UNAME_S)),MINGW)
        IS_WINDOWS = 1
    else ifeq ($(findstring MSYS,$(UNAME_S)),MSYS)
        IS_WINDOWS = 1
    else
        IS_WINDOWS = 0
    endif
endif

# UCRT64 支持 (无 MSYS2 依赖)
ifdef UCRT64
    CC = D:/msys64/ucrt64/bin/gcc
    IS_WINDOWS = 1
endif

# 编译器设置 (可被 Makefile.config 覆盖)
CC ?= gcc

# Windows 平台库文件
WINDOWS_LIBS = -lws2_32

ifeq ($(IS_WINDOWS),1)
    # Windows 平台 (MinGW/MSYS2)
    CFLAGS ?= -Wall -O2 -D_WIN32
    LDFLAGS ?= $(WINDOWS_LIBS)
    PLATFORM_SRC = platform_win.c
    EXESUF = .exe
else
    # Linux / macOS 平台
    CFLAGS ?= -Wall -O2 -D_LINUX
    LDFLAGS ?=
    PLATFORM_SRC = platform_posix.c
    EXESUF =
endif

# 调试版本
ifeq ($(IS_WINDOWS),1)
    DEBUG_CFLAGS ?= -Wall -g -D_WIN32 -DDEBUG
else
    DEBUG_CFLAGS ?= -Wall -g -D_LINUX -DDEBUG
endif

# 目标文件 (由 lavaCC 目录编译输出)
TARGET = lc$(EXESUF)
TARGET_DEBUG = lc_debug$(EXESUF)

# LPP 预处理器
LPP = lpp$(EXESUF)
LPP_DEBUG = lpp_debug$(EXESUF)

# LavaX 虚拟机
LVM1 = lvm1$(EXESUF)
LVM2 = lvm2$(EXESUF)

# 反编译器
LDC = ldc$(EXESUF)

# 默认目标
all: lava-rt lc lvm1 lvm2 lpp ldc
	@echo "Build complete: $(TARGET), $(LVM1), $(LVM2), $(LPP), $(LDC), liblava-rt.a"

# ============== lavaRuntime 静态库 ==============
lava-rt:
	$(MAKE) -C lavaRuntime
	@echo "Build complete: liblava-rt.a"

# ============== Windows 打包 ==============
# 打包文件名 (带日期)
DATE := $(shell date +%Y%m%d)
PACKAGE_NAME = lavax-$(DATE).zip

# 打包目录
PACKAGE_DIR = release

# 需要打包的文件
PACKAGE_FILES = lc.exe lvm2.exe lpp.exe SDL.dll SDL2.dll README.md

# Windows 打包目标
package:
	@mkdir -p $(PACKAGE_DIR)
	@cp -f lc.exe $(PACKAGE_DIR)/
	@cp -f lavaVM/lvm2.exe $(PACKAGE_DIR)/ 2>/dev/null || cp -f lvm2.exe $(PACKAGE_DIR)/ 2>/dev/null || echo "lvm2.exe not found"
	@cp -f lpp.exe $(PACKAGE_DIR)/ 2>/dev/null || echo "lpp.exe not found"
	@cp -f SDL.dll $(PACKAGE_DIR)/ 2>/dev/null || echo "SDL.dll not found"
	@cp -f SDL2.dll $(PACKAGE_DIR)/ 2>/dev/null || echo "SDL2.dll not found"
	@cp -f README.md $(PACKAGE_DIR)/
	@cd $(PACKAGE_DIR) && zip -r $(PACKAGE_NAME) lc.exe lvm2.exe lpp.exe SDL.dll SDL2.dll README.md 2>/dev/null || powershell Compress-Archive -Force lc.exe,lvm2.exe,lpp.exe,SDL.dll,SDL2.dll,README.md $(PACKAGE_NAME)
	@echo ""
	@echo "=========================================="
	@echo "打包完成: $(PACKAGE_DIR)/$(PACKAGE_NAME)"
	@echo "包含文件: lc.exe, lvm2.exe, lpp.exe, SDL.dll, SDL2.dll, README.md"
	@echo "=========================================="

# 清理打包目录
package-clean:
	@rm -rf $(PACKAGE_DIR)
	@echo "清理完成"
# 编译 lavaVM 目录中的 lvm2
lvm2: lava-rt
	$(MAKE) -C lavaVM

# 编译 lavaInterpreter 目录中的 lvm1
lvm1:
	$(MAKE) -C lavaInterpreter

# 编译 lc (调用 lavaCC 目录)
lc: lpp
	$(MAKE) -C lavaCC

# 编译 ldc (调用 lavaDecompiler 目录)
ldc:
	$(MAKE) -C lavaDecompiler

# 调试版本
debug:
	$(MAKE) -C lavaCC debug
	@echo "Debug build complete: lc_debug"

# lpp - LavaX 预处理器
lpp:
	$(MAKE) -C lavaPP
	@echo "Build complete: $(LPP)"

# lpp_debug - 预处理器调试版本
lpp_debug:
	$(MAKE) -C lavaPP debug
	@echo "Build complete: $(LPP_DEBUG)"

# 清理
clean:
ifeq ($(IS_WINDOWS),1)
	del /Q *.o 2>nul || rm -f *.o *_debug.o 2>nul
	del /Q $(TARGET) $(TARGET_DEBUG) 2>nul || rm -f $(TARGET) $(TARGET_DEBUG) 2>nul
	del /Q $(LPP) $(LPP_DEBUG) 2>nul || rm -f $(LPP) $(LPP_DEBUG) 2>nul
	del /Q liblava-rt.a 2>nul || rm -f liblava-rt.a 2>nul
else
	rm -f *.o *_debug.o $(TARGET) $(TARGET_DEBUG) $(INTERPRETER)
	rm -f $(LPP) $(LPP_DEBUG)
	rm -f liblava-rt.a
endif
	$(MAKE) -C lavaCC clean
	$(MAKE) -C lavaDecompiler clean
	$(MAKE) -C lavaVM clean
	$(MAKE) -C lavaInterpreter clean
	$(MAKE) -C lavaRuntime clean
	@echo "Clean complete"

# 安装（可选）
install: $(TARGET) lvm1 lpp
	install -m 755 $(TARGET) /usr/local/bin/
	install -m 755 ldc /usr/local/bin/
	install -m 755 lvm1 /usr/local/bin/
	install -m 755 $(LPP) /usr/local/bin/
	$(MAKE) -C lavaVM install
	@echo "Installed to /usr/local/bin/$(TARGET), ldc, lvm1, lvm2, $(LPP)"
	cd npm && npm run build && npm i -g .
	@echo "NPM package installed globally"

# 卸载
uninstall:
	rm -f /usr/local/bin/$(TARGET)
	rm -f /usr/local/bin/ldc
	rm -f /usr/local/bin/lvm1
	rm -f /usr/local/bin/lvm2
	rm -f /usr/local/bin/$(LPP)
	@echo "Uninstalled /usr/local/bin/$(TARGET), ldc, lvm1, lvm2, $(LPP)"

# 显示帮助
help:
	@echo "LavaX C Compiler Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all      - Build release version (default: lc, lvm1, lvm2, lpp, ldc, lava-rt)"
	@echo "  debug    - Build debug version"
	@echo "  lava-rt  - Build Lava Runtime static library (liblava-rt.a)"
	@echo "  ldc      - Build LavaX bytecode decompiler"
	@echo "  lvm1     - Build LAV interpreter v1 (SDL1 graphics)"
	@echo "  lvm2     - Build LAV interpreter v2 (SDL2 graphics)"
	@echo "  lpp      - Build LavaX preprocessor"
	@echo "  lpp_debug- Build LavaX preprocessor (debug)"
	@echo "  clean    - Clean build artifacts"
	@echo "  clean_tests - Clean test .lav files"
	@echo "  install  - Install to /usr/local/bin"
	@echo "  uninstall- Uninstall from /usr/local/bin"
	@echo "  help     - Show this help"
	@echo "  build_tests - Build test files in test/"
	@echo "  run_tests   - Run all .lav files in test/"
	@echo "  interpreter - Build LAV interpreter (no graphics)"

# 测试目标
TEST_DIR = test
TEST_FILES = $(wildcard $(TEST_DIR)/*.c)
TEST_OUTPUT = $(TEST_FILES:.c=.lav)

build_tests: $(TARGET)
	@for src in $(TEST_FILES); do \
		out="$${src%.c}.lav"; \
		if [ -f "$$out" ]; then \
			echo "Skipped: $$src (exists: $$out)"; \
		else \
			./$(TARGET) "$$src" -o "$$out" -a || exit 1; \
			echo "Compiled: $$src"; \
		fi; \
	done
	@echo "All tests compiled successfully"

# LAV 字节码解释器 (无图形版本)
INTERPRETER = lav_interpreter
INTERPRETER_SRC = lav_interpreter.c

# SDL 编译选项 (如果 Makefile.config 存在则使用其中的值)
SDL_CFLAGS ?= $(shell pkg-config --cflags sdl 2>/dev/null || echo "-DUSE_SDL -I/usr/include/SDL")
SDL_LIBS ?= $(shell pkg-config --libs sdl 2>/dev/null || echo "-lSDL")

interpreter: $(INTERPRETER)
	@echo "Build complete: $(INTERPRETER)"

$(INTERPRETER): $(INTERPRETER_SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< -lm

# 运行 test 目录所有.lav 文件
LAV_FILES = $(wildcard $(TEST_DIR)/*.lav)

run_tests: $(TARGET) lvm1 build_tests
	@$(MAKE) -C lavaVM
	@echo "Running all .lav files..."
	@for lav in $(LAV_FILES); do \
		if [ -f "$$lav" ]; then \
			filename=$$(basename "$$lav"); \
			echo "=== Running $$lav ==="; \
			./lvm2 "$$lav" ; \
			echo ""; \
		fi; \
	done
	@echo "All tests completed"

# 清理测试文件
clean_tests:
	rm -f $(TEST_DIR)/*.lav
	@echo "Test files cleaned"

# ============== 单元测试 ==============

# 单元测试源文件
UNIT_TESTS = test/test_vdc test/test_palette test/test_draw_mode test/test_font

# 编译并运行单元测试
test: $(UNIT_TESTS)
	@echo ""
	@echo "=========================================="
	@echo "运行所有单元测试"
	@echo "=========================================="
	@for test in $(UNIT_TESTS); do \
		echo ""; \
		./$$test; \
		if [ $$? -ne 0 ]; then \
			echo "测试失败: $$test"; \
			exit 1; \
		fi; \
	done
	@echo ""
	@echo "=========================================="
	@echo "所有单元测试通过!"
	@echo "=========================================="

# 编译 VDC 测试
test/test_vdc: test/test_vdc.c src/graph_vw.c src/font.c
	$(CC) $(CFLAGS) -I. -o $@ test/test_vdc.c src/graph_vw.c src/font.c -lm

# 编译调色板测试
test/test_palette: test/test_palette.c src/lcd.c
	$(CC) $(CFLAGS) -I. -o $@ test/test_palette.c src/lcd.c -lm

# 编译绘图模式测试
test/test_draw_mode: test/test_draw_mode.c src/graph_vw.c src/font.c
	$(CC) $(CFLAGS) -I. -o $@ test/test_draw_mode.c src/graph_vw.c src/font.c -lm

# 编译字体测试
test/test_font: test/test_font.c src/font.c
	$(CC) $(CFLAGS) -I. -o $@ test/test_font.c src/font.c -lm

# ============== LPP 预处理器测试 ==============
# 暂时跳过，因为 LPP 源文件不存在
# LPP 测试程序
# TEST_LPP_BIN = test_lpp_bin

# 编译并运行 LPP 测试
# test_lpp: $(LPP) $(TEST_LPP_BIN)
# 	@./$(TEST_LPP_BIN)

# 编译 LPP 测试程序
# $(TEST_LPP_BIN): test_lpp.c
# 	$(CC) $(CFLAGS) -o $@ test_lpp.c

.PHONY: all debug clean clean_tests install uninstall help test interpreter lc lvm1 lvm2 run_tests build_tests unit_tests lpp lpp_debug package package-clean lava-rt
