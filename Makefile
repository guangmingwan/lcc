# Makefile for LavaX C Compiler (Linux/POSIX)
#
# 使用方法:
#   ./configure     - 配置编译选项
#   make            - 编译
#   make clean      - 清理
#   make debug      - 调试版本
#   make test       - 编译并运行单元测试
#

# 包含 configure 生成的配置文件 (如果存在)
-include Makefile.config

# 编译器设置 (可被 Makefile.config 覆盖)
CC ?= gcc
CFLAGS ?= -Wall -O2 -D_LINUX
ifeq ($(OS),Windows_NT)
    # Windows 平台：添加 ws2_32 库
    LDFLAGS ?= -lws2_32
else
    # Linux / macOS 平台：不添加任何额外链接库
    LDFLAGS ?=
endif

# 调试版本
DEBUG_CFLAGS ?= -Wall -g -D_LINUX -DDEBUG

# 目标文件
TARGET = lc
TARGET_DEBUG = lc_debug
LVM = lvm1

# LPP 预处理器
LPP = lpp
LPP_DEBUG = lpp_debug

# 源文件
SRCS = cmain.c cpre.c clex.c cexp.c cdecl.c cerror.c platform_posix.c lavaVM/utf8gb.c
OBJS = $(SRCS:.c=.o)
OBJS_DEBUG = $(SRCS:.c=_debug.o)

# 头文件依赖
HEADERS = platform.h comm.h code.h

# 图形模块源文件
GRAPH_SRCS = src/graph_vw.c src/lcd.c src/font.c
GRAPH_OBJS = $(GRAPH_SRCS:.c=.o)

# 默认目标
all: $(TARGET) $(LVM) lvm2 lpp
	@echo "Build complete: $(TARGET), $(LVM), lvm2, $(LPP)"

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
lvm2:
	$(MAKE) -C lavaVM

# 调试版本
debug: lc_debug
	@echo "Debug build complete: lc_debug"

# lc_debug - 直接用 -g 编译调试版本 (不经过中间目标文件)
lc_debug: $(SRCS) $(HEADERS)
	$(CC) $(DEBUG_CFLAGS) $(LDFLAGS) -o $@ $(SRCS) -lm
	@echo "Build complete: $@"

# lpp - LavaX 预处理器
lpp:
	$(MAKE) -C lavaPP
	@echo "Build complete: $(LPP)"

# lpp_debug - 预处理器调试版本
lpp_debug:
	$(MAKE) -C lavaPP debug
	@echo "Build complete: $(LPP_DEBUG)"

# 链接目标文件
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

# 编译源文件
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

%_debug.o: %.c $(HEADERS)
	$(CC) $(DEBUG_CFLAGS) -c $< -o $@

# 清理
clean:
	rm -f $(OBJS) $(OBJS_DEBUG) $(TARGET) $(TARGET_DEBUG) $(INTERPRETER) $(LVM)
	rm -f $(LPP) $(LPP_DEBUG)
	$(MAKE) -C lavaVM clean
	@echo "Clean complete"

# 安装（可选）
install: $(TARGET) $(LVM) lpp
	install -m 755 $(TARGET) /usr/local/bin/
	install -m 755 $(LVM) /usr/local/bin/
	install -m 755 $(LPP) /usr/local/bin/
	$(MAKE) -C lavaVM install
	@echo "Installed to /usr/local/bin/$(TARGET), $(LVM), lvm2, $(LPP)"

# 卸载
uninstall:
	rm -f /usr/local/bin/$(TARGET)
	rm -f /usr/local/bin/$(LVM)
	rm -f /usr/local/bin/lvm2
	rm -f /usr/local/bin/$(LPP)
	@echo "Uninstalled /usr/local/bin/$(TARGET), $(LVM), lvm2, $(LPP)"

# 显示帮助
help:
	@echo "LavaX C Compiler Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all      - 编译发布版本 (默认)"
	@echo "  debug    - 编译调试版本"
	@echo "  lpp      - 编译 LavaX 预处理器"
	@echo "  lpp_debug- 编译 LavaX 预处理器 (调试版本)"
	@echo "  clean    - 清理编译产物"
	@echo "  install  - 安装到 /usr/local/bin"
	@echo "  uninstall- 从 /usr/local/bin 卸载"
	@echo "  help     - 显示此帮助信息"
	@echo "  build_tests - 编译 test 目录中的测试文件"
	@echo "  run_tests   - 运行 test 目录所有.lav 文件"
	@echo "  interpreter - 编译 LAV 字节码解释器"

# 测试目标
TEST_DIR = test
TEST_FILES = $(wildcard $(TEST_DIR)/*.c)
TEST_OUTPUT = $(TEST_FILES:.c=.lav)

build_tests: $(TARGET) $(TEST_OUTPUT)
	@echo "All tests compiled successfully"

$(TEST_DIR)/%.lav: $(TEST_DIR)/%.c $(TARGET)
	./$(TARGET) $< -o $@ -a
	@echo "Compiled: $<"

# LAV 字节码解释器
INTERPRETER = lav_interpreter
INTERPRETER_SRC = lav_interpreter.c

# 图形模块源文件
GRAPH_SRC = src/graph_vw.c src/lcd.c src/font.c

# SDL 编译选项 (如果 Makefile.config 存在则使用其中的值)
SDL_CFLAGS ?= $(shell pkg-config --cflags sdl 2>/dev/null || echo "-DUSE_SDL -I/usr/include/SDL")
SDL_LIBS ?= $(shell pkg-config --libs sdl 2>/dev/null || echo "-lSDL")

interpreter: $(INTERPRETER)
	@echo "Build complete: $(INTERPRETER)"

$(INTERPRETER): $(INTERPRETER_SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< -lm

# SDL1 图形版本解释器 (lvm) - 包含新的图形模块
$(LVM): $(INTERPRETER_SRC) $(GRAPH_SRC)
	$(CC) $(CFLAGS) -DUSE_SDL $(SDL_CFLAGS) -I. -o $@ $(INTERPRETER_SRC) $(GRAPH_SRC) -lm $(SDL_LIBS) $(LDFLAGS)
	@echo "Build complete: $(LVM) (SDL1 + 有标准输出版本)"

# 运行 test 目录所有.lav 文件
LAV_FILES = $(wildcard $(TEST_DIR)/*.lav)

run_tests: $(TARGET) $(LVM) build_tests
	@$(MAKE) -C lavaVM
	@echo "Running all .lav files..."
	@for lav in $(LAV_FILES); do \
		if [ -f "$$lav" ]; then \
			filename=$$(basename "$$lav"); \
			echo "=== Running $$lav ==="; \
			if echo "$$filename" | grep -q "^cli"; then \
				echo "" | ./$(LVM) "$$lav"; \
			elif echo "$$filename" | grep -q "^gui"; then \
				./lvm2 "$$lav" -g; \
			else \
				echo "" | ./$(LVM) "$$lav"; \
			fi; \
			echo ""; \
		fi; \
	done
	@echo "All tests completed"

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

.PHONY: all debug clean install uninstall help test interpreter lvm2 run_tests build_tests unit_tests lpp lpp_debug package package-clean
