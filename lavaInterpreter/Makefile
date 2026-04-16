# Makefile for LavaX Interpreter (lvm1)
# SDL1 version with stdout support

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

# 配置文件
CONFIG_FILE := Makefile.config

# 如果 Makefile.config 不存在且目标不是 clean/config/help，则提示运行 configure
ifeq ($(wildcard $(CONFIG_FILE)),)
    ifneq ($(MAKECMDGOALS),clean)
    ifneq ($(MAKECMDGOALS),config)
    ifneq ($(MAKECMDGOALS),help)
        $(warning Makefile.config not found. Run 'make config' first or it will be auto-generated.)
        CONFIG_MISSING := 1
    endif
    endif
    endif
endif

# 包含配置文件
-include $(CONFIG_FILE)

# 编译器设置 (Makefile.config 已定义则使用其值，否则使用默认值)
ifndef CC
    CC = gcc
endif

# 根据平台设置编译选项 (Makefile.config 可覆盖)
ifndef CFLAGS
    ifeq ($(IS_WINDOWS),1)
        CFLAGS = -Wall -O2 -D_WIN32
    else
        CFLAGS = -Wall -O2 -D_LINUX
    endif
endif

ifndef LDFLAGS
    ifeq ($(IS_WINDOWS),1)
        LDFLAGS = -lws2_32 -lmingw32 -lSDLmain -lSDL
    else
        LDFLAGS = -lSDL -lm
    endif
endif

# 平台相关源文件
ifeq ($(IS_WINDOWS),1)
    PLATFORM_SRC = ../common/platform_win.c
    PLATFORM_OBJ = platform_win.o
    EXESUF = .exe
else
    PLATFORM_SRC = ../common/platform_posix.c
    PLATFORM_OBJ = platform_posix.o
    EXESUF =
endif

# SDL1 支持 (追加到 CFLAGS)
CFLAGS += -DUSE_SDL -I../common -I../lavaRuntime

# 目标文件
BIN = ../lvm1$(EXESUF)

# 源文件 (链接 liblava-rt.a，不使用重复的 graph_vw)
SRCS = lav_interpreter.c lcd.c font.c ../common/ldb.c
OBJS = $(SRCS:.c=.o) $(PLATFORM_OBJ)

# 默认目标 - 依赖配置文件
all: $(CONFIG_FILE) $(BIN)
	@echo "Build complete: $(BIN) (SDL1 + stdout version)"

# 自动生成配置文件
$(CONFIG_FILE): configure
	@echo "Generating $(CONFIG_FILE)..."
	@bash ./configure

# 重新配置
config: $(CONFIG_FILE)
	@echo "Configuration updated."

# 链接 - 依赖 liblava-rt.a
$(BIN): $(OBJS) ../liblava-rt.a
	$(CC) -o $(BIN) $(OBJS) -L.. -llava-rt $(LDFLAGS)

# 编译
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 platform 文件
platform_win.o: ../common/platform_win.c
	$(CC) $(CFLAGS) -c $< -o $@

platform_posix.o: ../common/platform_posix.c
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 ldb from common directory
ldb.o: ../common/ldb.c ../common/ldb.h
	$(CC) $(CFLAGS) -c $< -o $@

# 清理
clean:
	rm -f $(OBJS) $(BIN)

# 安装
install: $(BIN)
	install -m 755 $(BIN) $(PREFIX)/bin/

# 帮助
help:
	@echo "LavaX Interpreter (lvm1) - SDL1 版本"
	@echo ""
	@echo "可用目标:"
	@echo "  all      - 编译项目 (默认)"
	@echo "  clean    - 清理编译文件"
	@echo "  config   - 重新运行 configure"
	@echo "  install  - 安装到 $(PREFIX)/bin"
	@echo "  help     - 显示此帮助信息"
	@echo ""
	@echo "首次运行会自动执行 ./configure 生成 Makefile.config"

.PHONY: all clean install config help
