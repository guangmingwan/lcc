# Makefile for LavaX C Compiler (Linux/POSIX)
# 
# 使用方法:
#   make          - 编译
#   make clean    - 清理
#   make debug    - 调试版本
#

# 编译器设置
CC = gcc
CFLAGS = -Wall -O2 -D_LINUX
LDFLAGS =

# 调试版本
DEBUG_CFLAGS = -Wall -g -D_LINUX -DDEBUG

# 目标文件
TARGET = lc
TARGET_DEBUG = lc_debug
LVM = lvm

# 源文件
SRCS = cmain.c cpre.c clex.c cexp.c cdecl.c cerror.c platform_posix.c
OBJS = $(SRCS:.c=.o)
OBJS_DEBUG = $(SRCS:.c=_debug.o)

# 头文件依赖
HEADERS = platform.h comm.h code.h

# 默认目标
all: $(TARGET) $(LVM)
	@echo "Build complete: $(TARGET), $(LVM)"

# 调试版本
debug: $(TARGET_DEBUG)
	@echo "Debug build complete: $(TARGET_DEBUG)"

# 链接目标文件
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(TARGET_DEBUG): $(OBJS_DEBUG)
	$(CC) $(DEBUG_CFLAGS) $(LDFLAGS) -o $@ $^

# 编译源文件
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

%_debug.o: %.c $(HEADERS)
	$(CC) $(DEBUG_CFLAGS) -c $< -o $@

# 清理
clean:
	rm -f $(OBJS) $(OBJS_DEBUG) $(TARGET) $(TARGET_DEBUG) $(INTERPRETER) $(LVM)
	@echo "Clean complete"

# 安装（可选）
install: $(TARGET) $(LVM)
	install -m 755 $(TARGET) /usr/local/bin/
	install -m 755 $(LVM) /usr/local/bin/
	@echo "Installed to /usr/local/bin/$(TARGET) and /usr/local/bin/$(LVM)"

# 卸载
uninstall:
	rm -f /usr/local/bin/$(TARGET)
	rm -f /usr/local/bin/$(LVM)
	@echo "Uninstalled /usr/local/bin/$(TARGET) and /usr/local/bin/$(LVM)"

# 显示帮助
help:
	@echo "LavaX C Compiler Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all      - 编译发布版本 (默认)"
	@echo "  debug    - 编译调试版本"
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

# SDL2 编译选项
SDL_CFLAGS = $(shell pkg-config --cflags sdl2 2>/dev/null || echo "-DUSE_SDL2 -I/usr/include/SDL2")
SDL_LIBS = $(shell pkg-config --libs sdl2 2>/dev/null || echo "-lSDL2")

interpreter: $(INTERPRETER)
	@echo "Build complete: $(INTERPRETER)"

$(INTERPRETER): $(INTERPRETER_SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $< -lm

# SDL2 图形版本解释器 (lvm)
$(LVM): $(INTERPRETER_SRC)
	$(CC) $(CFLAGS) -DUSE_SDL2 $(SDL_CFLAGS) -o $@ $< -lm $(SDL_LIBS)
	@echo "Build complete: $(LVM) (SDL2 enabled)"

# 运行 test 目录所有.lav 文件
LAV_FILES = $(wildcard $(TEST_DIR)/*.lav)

run_tests: $(TARGET) $(INTERPRETER) build_tests
	@echo "Running all .lav files with $(INTERPRETER)..."
	@for lav in $(LAV_FILES); do \
		if [ -f "$$lav" ]; then \
			echo "=== Running $$lav ==="; \
			./$(INTERPRETER) "$$lav"; \
			echo ""; \
		fi; \
	done
	@echo "All tests completed"

.PHONY: all debug clean install uninstall help test interpreter lvm run_tests build_tests
