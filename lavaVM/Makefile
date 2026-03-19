# Makefile for LavaX VM
# Include generated configuration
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

ifndef TOP
 TOP = .
 INCLUDED = no
endif

# 检查 config.mk 是否存在
ifeq ($(wildcard $(TOP)/config.mk),)
  ifneq ($(findstring $(MAKECMDGOALS),clean distclean),)
    # clean/distclean 目标允许 config.mk 不存在
  else ifeq ($(MAKECMDGOALS),)
    # 默认目标，提示运行 configure
    $(error config.mk 不存在，请先运行：./configure)
  else
    # 其他目标，提示运行 configure
    $(error config.mk 不存在，请先运行：./configure)
  endif
else
  # config.mk 存在时才包含
  ifeq ($(findstring $(MAKECMDGOALS),clean distclean),)
   include $(TOP)/config.mk
  endif
endif
ifeq ($(IS_WINDOWS),1)
    # Windows 平台 (MinGW/MSYS2)
    CFLAGS ?= -Wall -O2 -D_WIN32
    LDFLAGS ?= $(WINDOWS_LIBS)
    PLATFORM_SRC = ../common/platform_win.c
    PLATFORM_OBJ = platform_win.o
    EXESUF = .exe
else
    # Linux / macOS 平台
    CFLAGS ?= -Wall -O2 -D_LINUX
    LDFLAGS ?=
    PLATFORM_SRC = ../common/platform_posix.c
    PLATFORM_OBJ = platform_posix.o
    EXESUF =
endif
# Source files (排除 platform 文件，使用 common 目录)
SRCS = $(filter-out platform_%.c, $(wildcard *.c)) 
OBJS = $(SRCS:.c=.o) $(PLATFORM_OBJ)

# Default target
all: $(BIN)

# Link
$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $(BIN) $(LDFLAGS)

# Compile
%.o: %.c
	$(CC) $(CFLAGS) -I../common -c $< -o $@

# Compile platform files from common directory
platform_win.o: ../common/platform_win.c
	$(CC) $(CFLAGS) -I../common -c $< -o $@

platform_posix.o: ../common/platform_posix.c
	$(CC) $(CFLAGS) -I../common -c $< -o $@

# Clean
clean:
	rm -f $(OBJS) $(BIN)

# Install
install: $(BIN)
	install -m 755 $(BIN) $(PREFIX)/bin/

.PHONY: all clean install
