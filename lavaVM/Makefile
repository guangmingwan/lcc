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

# 检查 config.mk 是否存在，不存在则自动运行 configure
CONFIG_MK := $(TOP)/config.mk

# 定义需要跳过 config.mk 检查的目标
SKIP_CONFIG_CHECK := clean distclean

# 当 configure 文件变更时，自动重新生成 config.mk
$(CONFIG_MK): $(TOP)/configure
	$(info running ./configure to Generate configuration file...)
	@chmod +x ./configure 2>/dev/null
	@./configure 2>&1

# 如果目标不是 clean/distclean，则检查并生成 config.mk
ifeq ($(filter $(SKIP_CONFIG_CHECK),$(MAKECMDGOALS)),)
  # 确保 config.mk 存在且是最新的
  ifeq ($(wildcard $(CONFIG_MK)),)
    $(info running ./configure to Generate configuration file...)
    DUMMY := $(shell chmod +x ./configure 2>/dev/null; ./configure 2>&1)
  else
    # 检查 config.mk 是否需要更新（依赖于 configure）
	$(MAKE) $(CONFIG_MK)
  endif
  include $(CONFIG_MK)
endif
ifeq ($(IS_WINDOWS),1)
    # Windows 平台 (MinGW/MSYS2)
    CFLAGS ?= -Wall -O2 -D_WIN32 -I../lavaRuntime -I../lavaRuntime/graph
    LDFLAGS ?= $(WINDOWS_LIBS)
    PLATFORM_SRC = ../common/platform_win.c
    PLATFORM_OBJ = platform_win.o
    EXESUF = .exe
else
    # Linux / macOS 平台
    CFLAGS ?= -Wall -O2 -D_LINUX -I../lavaRuntime -I../lavaRuntime/graph
    LDFLAGS ?=
    PLATFORM_SRC = ../common/platform_posix.c
    PLATFORM_OBJ = platform_posix.o
    EXESUF =
endif
# Source files (排除 platform、ldb、graph_vw 文件，使用 common 目录和 lavaRuntime)
SRCS = $(filter-out platform_%.c ldb.c graph_vw.c, $(wildcard *.c)) 
COMMON_OBJ = ldb.o
OBJS = $(SRCS:.c=.o) $(PLATFORM_OBJ) $(COMMON_OBJ)

# Default target - force target generation even if BIN is not yet defined
.DEFAULT_GOAL := all

all:
	@$(MAKE) --no-print-directory $(BIN)$(EXESUF)

# Link - 依赖 liblava-rt.a
$(BIN)$(EXESUF): $(OBJS) ../liblava-rt.a
	$(CC) $(OBJS) -o $(BIN)$(EXESUF) -L.. -llava-rt $(LDFLAGS)

# Compile
%.o: %.c
	$(CC) $(CFLAGS) -I../common -c $< -o $@

# Compile platform files from common directory
platform_win.o: ../common/platform_win.c
	$(CC) $(CFLAGS) -I../common -c $< -o $@

platform_posix.o: ../common/platform_posix.c
	$(CC) $(CFLAGS) -I../common -c $< -o $@

# Compile ldb from common directory
ldb.o: ../common/ldb.c ../common/ldb.h
	$(CC) $(CFLAGS) -I../common -c $< -o $@

# Clean
clean:
	rm -f $(OBJS) $(BIN)$(EXESUF)

# Install
install: $(BIN)$(EXESUF)
	install -m 755 $(BIN)$(EXESUF) $(PREFIX)/bin/

.PHONY: all clean install
