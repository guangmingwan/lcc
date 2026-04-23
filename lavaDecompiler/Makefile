# Makefile for LavaX Decompiler (lavaDecompiler)

-include ../Makefile.config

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

ifdef UCRT64
    CC = D:/msys64/ucrt64/bin/gcc
    IS_WINDOWS = 1
endif

CC ?= gcc
ifeq ($(notdir $(CC)),cc)
    RESOLVED_CC := $(shell command -v $(CC) 2>/dev/null)
    ifneq ($(RESOLVED_CC),)
        CC := $(patsubst %/cc,%/gcc,$(RESOLVED_CC))
    else
        CC := gcc
    endif
endif

WINDOWS_LIBS = -lws2_32

ifeq ($(IS_WINDOWS),1)
    CFLAGS ?= -Wall -O2 -D_WIN32
    LDFLAGS ?= $(WINDOWS_LIBS)
    EXESUF = .exe
else
    CFLAGS ?= -Wall -O2 -D_LINUX
    LDFLAGS ?=
    EXESUF =
endif

DEBUG_CFLAGS ?= -Wall -g

TARGET = ../ldc$(EXESUF)
TARGET_DEBUG = ../ldc_debug$(EXESUF)

LOCAL_SRCS = main.c
PLATFORM_SRC = ../common/platform_posix.c
UTF8GB_SRC = ../lavaRuntime/utf8gb.c

ifeq ($(IS_WINDOWS),1)
    PLATFORM_SRC = ../common/platform_win.c
endif

OBJS = main.o platform_support.o utf8gb.o
OBJS_DEBUG = main_debug.o platform_support_debug.o utf8gb_debug.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -I. -I../common -I../lavaCC $(LDFLAGS) -o $@ $^ -lm

debug: $(TARGET_DEBUG)

$(TARGET_DEBUG): $(OBJS_DEBUG)
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -I../lavaCC $(LDFLAGS) -o $@ $^ -lm

main.o: main.c
	$(CC) $(CFLAGS) -I. -I../common -I../lavaCC -c $< -o $@

main_debug.o: main.c
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -I../lavaCC -c $< -o $@

platform_support.o: $(PLATFORM_SRC)
	$(CC) $(CFLAGS) -I. -I../common -I../lavaCC -c $< -o $@

platform_support_debug.o: $(PLATFORM_SRC)
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -I../lavaCC -c $< -o $@

utf8gb.o: $(UTF8GB_SRC)
	$(CC) $(CFLAGS) -I. -I../common -I../lavaCC -I../lavaVM -c $< -o $@

utf8gb_debug.o: $(UTF8GB_SRC)
	$(CC) $(DEBUG_CFLAGS) -I. -I../common -I../lavaCC -I../lavaVM -c $< -o $@

clean:
ifeq ($(IS_WINDOWS),1)
	del /Q *.o 2>nul || rm -f *.o *_debug.o 2>nul
else
	rm -f *.o *_debug.o
endif

.PHONY: all debug clean
