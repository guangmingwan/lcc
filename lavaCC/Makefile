# --------------------------------------------------------------------------
#
# Tiny C Compiler Makefile
#

ifndef TOP
 TOP = .
 INCLUDED = no
endif

# 默认目标（必须在条件判断之前定义）
all: $(TARGET)

# 检查 config.mk 是否存在，不存在则自动运行 configure
CONFIG_MAK := $(TOP)/config.mk

# 定义需要跳过 config.mk 检查的目标
SKIP_CONFIG_CHECK := clean distclean

# 当 configure 文件变更时，自动重新生成 config.mk
$(CONFIG_MAK): $(TOP)/configure
	$(info running ./configure to Generate configuration file...)
	@chmod +x ./configure 2>/dev/null
	@./configure 2>&1

# 如果目标不是 clean/distclean，则检查并生成 config.mk
ifeq ($(filter $(SKIP_CONFIG_CHECK),$(MAKECMDGOALS)),)
  # 确保 config.mk 存在且是最新的
  ifeq ($(wildcard $(CONFIG_MAK)),)
    $(info running ./configure to Generate configuration file...)
    DUMMY := $(shell ./configure 2>&1)
  else
    # 检查 config.mk 是否需要更新（依赖于 configure）
	$(MAKE) $(CONFIG_MAK)
  endif
  include $(CONFIG_MAK)
endif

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

# UCRT64 支持
ifdef UCRT64
    CC = D:/msys64/ucrt64/bin/gcc
    IS_WINDOWS = 1
endif

# 编译器设置
CC ?= gcc
ifeq ($(notdir $(CC)),cc)
    RESOLVED_CC := $(shell command -v $(CC) 2>/dev/null)
    ifneq ($(RESOLVED_CC),)
        CC := $(patsubst %/cc,%/gcc,$(RESOLVED_CC))
    else
        CC := gcc
    endif
endif

# Windows 平台库文件
WINDOWS_LIBS = -lws2_32

ifeq ($(IS_WINDOWS),1)
    CFLAGS ?= -Wall -O2 -std=gnu99 -Wno-declaration-after-statement -D_WIN32
    LDFLAGS ?= $(WINDOWS_LIBS)
    EXESUF = .exe
else
    CFLAGS ?= -Wall -O2 -std=gnu99 -Wno-declaration-after-statement -D_LINUX
    LDFLAGS ?=
    EXESUF =
endif

# 调试版本
ifeq ($(IS_WINDOWS),1)
    DEBUG_CFLAGS ?= -Wall -g -std=gnu99 -Wno-declaration-after-statement -D_WIN32 -DDEBUG
else
    DEBUG_CFLAGS ?= -Wall -g -std=gnu99 -Wno-declaration-after-statement -D_LINUX -DDEBUG
endif

# 目标文件 (输出到父目录)
TARGET = ../lc$(EXESUF)
TARGET_DEBUG = ../lc_debug$(EXESUF)

# 源文件 (本地源文件)
LOCAL_SRCS = main.c pre.c lex.c exp.c decl.c error.c debug.c stmt.c
EXT_SRCS = ../lavaRuntime/utf8gb.c
PLATFORM_SRC = ../common/platform_posix.c

# Windows 平台
ifeq ($(IS_WINDOWS),1)
    PLATFORM_SRC = ../common/platform_win.c
endif

OBJS = $(LOCAL_SRCS:.c=.o) utf8gb.o platform_posix.o
OBJS_DEBUG = $(LOCAL_SRCS:.c=_debug.o) utf8gb_debug.o platform_posix_debug.o

# Windows 平台对象文件
ifeq ($(IS_WINDOWS),1)
    OBJS = $(LOCAL_SRCS:.c=.o) utf8gb.o platform_win.o
    OBJS_DEBUG = $(LOCAL_SRCS:.c=_debug.o) utf8gb_debug.o platform_win_debug.o
endif

# 默认目标
all: $(TARGET)

# 头文件依赖
HEADERS = comm.h code.h debug.h
COMMON_HEADERS = ../common/platform.h

# 链接目标文件
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -I. -I../common $(LDFLAGS) -o $@ $^ -lm

# 调试版本
debug: $(TARGET_DEBUG)

$(TARGET_DEBUG): $(SRCS) $(EXT_SRCS) $(HEADERS) $(COMMON_HEADERS)
	$(CC) $(DEBUG_CFLAGS) -I. -I../common $(LDFLAGS) -o $@ $(SRCS) $(EXT_SRCS) -lm

# 编译源文件
%.o: %.c $(HEADERS) $(COMMON_HEADERS)
	$(CC) $(CFLAGS) -I. -I../common -c $< -o $@

%_debug.o: %.c $(HEADERS) $(COMMON_HEADERS)
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -c $< -o $@

# 编译外部源文件 (lavaRuntime/utf8gb.c)
utf8gb.o: ../lavaRuntime/utf8gb.c
	$(CC) $(CFLAGS) -I. -I../common -I../lavaRuntime -c $< -o $@

utf8gb_debug.o: ../lavaRuntime/utf8gb.c
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -I../lavaRuntime -c $< -o $@

# 编译 platform 源文件 (输出到当前目录)
platform_win.o: ../common/platform_win.c
	$(CC) $(CFLAGS) -I. -I../common -c $< -o $@

platform_posix.o: ../common/platform_posix.c
	$(CC) $(CFLAGS) -I. -I../common -c $< -o $@

platform_win_debug.o: ../common/platform_win.c
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -c $< -o $@

platform_posix_debug.o: ../common/platform_posix.c
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -c $< -o $@

# 清理
clean:
ifeq ($(IS_WINDOWS),1)
	del /Q *.o 2>nul || rm -f *.o *_debug.o 2>nul
else
	rm -f *.o *_debug.o
endif

.PHONY: all debug clean
