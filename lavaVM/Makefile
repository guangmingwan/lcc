# Makefile for LavaX VM
# Include generated configuration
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

# Source files
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

# Default target
all: $(BIN)

# Link
$(BIN): $(OBJS)
	$(CC) $(OBJS) -o $(BIN) $(LDFLAGS)

# Compile
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(OBJS) $(BIN)

# Install
install: $(BIN)
	install -m 755 $(BIN) $(PREFIX)/bin/

.PHONY: all clean install
