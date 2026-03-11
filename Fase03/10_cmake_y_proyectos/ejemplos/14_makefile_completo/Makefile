# Ejemplo 14: Makefile "production-ready"
# Incluye: src/include separados, auto-dependencias, debug/release,
# directorios de build, y targets de utilidad.

CC = gcc
CFLAGS_BASE = -Wall -Wextra -Wpedantic -std=c11 -Iinclude -MMD -MP
LDFLAGS = -lm
BIN = programa

# Debug/Release
DEBUG ?= 0
ifeq ($(DEBUG), 1)
    CFLAGS = $(CFLAGS_BASE) -g -O0 -DDEBUG -fsanitize=address,undefined
    LDFLAGS += -fsanitize=address,undefined
    BUILD_DIR = build/debug
else
    CFLAGS = $(CFLAGS_BASE) -O2 -DNDEBUG
    BUILD_DIR = build/release
endif

# Archivos fuente y objetos
SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=$(BUILD_DIR)/%.o)
DEP = $(OBJ:.o=.d)

# Target por defecto
all: $(BUILD_DIR)/$(BIN)

# Enlazar
$(BUILD_DIR)/$(BIN): $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $^ -o $@ $(LDFLAGS)
	@echo "==> Compilado: $@"

# Compilar cada .c a .o
$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Incluir auto-dependencias
-include $(DEP)

# Ejecutar
run: $(BUILD_DIR)/$(BIN)
	@cd $(dir $(BUILD_DIR)/$(BIN)) && cd ../.. && ./$(BUILD_DIR)/$(BIN)

# Limpiar
clean:
	rm -rf build/

# Info
info:
	@echo "CC        = $(CC)"
	@echo "CFLAGS    = $(CFLAGS)"
	@echo "SRC       = $(SRC)"
	@echo "OBJ       = $(OBJ)"
	@echo "BUILD_DIR = $(BUILD_DIR)"
	@echo "DEBUG     = $(DEBUG)"

.PHONY: all clean run info
