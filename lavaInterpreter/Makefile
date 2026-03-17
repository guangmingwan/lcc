# Makefile for LavaX Interpreter (lvm1)
# SDL1 version with stdout support

# Include generated configuration
-include config.mk

# Default source files (can be overridden by config.mk)
SRCS ?= lav_interpreter.c graph_vw.c lcd.c font.c

# Object files
OBJS = $(SRCS:.c=.o)

# Default target
all: $(BIN)
	@echo "Build complete: $(BIN) (SDL1 + stdout version)"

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
