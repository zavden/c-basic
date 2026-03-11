# Ejemplo 05: Debug vs Release builds
# make DEBUG=1  → debug (assertions, sanitizers, sin optimizar)
# make          → release (optimizado, sin debug info)

CC = gcc
CFLAGS_BASE = -Wall -Wextra -std=c11
BIN = programa

DEBUG ?= 0

ifeq ($(DEBUG), 1)
    CFLAGS = $(CFLAGS_BASE) -g -O0 -DDEBUG -fsanitize=address,undefined
    LDFLAGS = -fsanitize=address,undefined
else
    CFLAGS = $(CFLAGS_BASE) -O2 -DNDEBUG
    LDFLAGS =
endif

all: $(BIN)

$(BIN): main.c
	$(CC) $(CFLAGS) $< -o $@ $(LDFLAGS)

clean:
	rm -f $(BIN)

info:
	@echo "DEBUG  = $(DEBUG)"
	@echo "CFLAGS = $(CFLAGS)"

.PHONY: all clean info
