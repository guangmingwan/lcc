# Makefile for LavaX Interpreter (lvm1)
# SDL1 version with stdout support

# 包含根目录的配置文件 (如果存在)
-include ../Makefile.config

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

# 编译器设置 (可被 Makefile.config 覆盖)
CC ?= gcc

# 根据平台设置编译选项
ifeq ($(IS_WINDOWS),1)
    # Windows 平台 (MinGW/MSYS2)
    CFLAGS ?= -Wall -O2 -D_WIN32
    LDFLAGS ?= -lws2_32 -lmingw32 -lSDLmain -lSDL
    PLATFORM_SRC = ../common/platform_win.c
    PLATFORM_OBJ = platform_win.o
    EXESUF = .exe
else
    # Linux / macOS 平台
    CFLAGS ?= -Wall -O2 -D_LINUX
    # 如果 Makefile.config 定义了 SDL_CFLAGS 和 SDL_LIBS，则使用它们
    ifdef SDL_CFLAGS
        CFLAGS += $(SDL_CFLAGS)
    endif
    ifdef SDL_LIBS
        LDFLAGS += $(SDL_LIBS) -lm
    else
        LDFLAGS += -lSDL -lm
    endif
    PLATFORM_SRC = ../common/platform_posix.c
    PLATFORM_OBJ = platform_posix.o
    EXESUF =
endif

# SDL1 支持
CFLAGS += -DUSE_SDL -I../common

# 目标文件
BIN = ../lvm1$(EXESUF)

# 源文件
SRCS = lav_interpreter.c graph_vw.c lcd.c font.c ../lavaVM/utf8gb.c
OBJS = $(SRCS:.c=.o) $(PLATFORM_OBJ)

# 默认目标
all: $(BIN)
	@echo "Build complete: $(BIN) (SDL1 + stdout version)"

# 链接
$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $(BIN) $(LDFLAGS)

# 编译
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 platform 文件
platform_win.o: ../common/platform_win.c
	$(CC) $(CFLAGS) -c $< -o $@

platform_posix.o: ../common/platform_posix.c
	$(CC) $(CFLAGS) -c $< -o $@

# 清理
clean:
	rm -f $(OBJS) $(BIN)

# 安装
install: $(BIN)
	install -m 755 $(BIN) $(PREFIX)/bin/

.PHONY: all clean install
