# Ejemplo 02: Reglas de patrón y variables automáticas
# %.o: %.c  — compila CUALQUIER .c a .o automáticamente
# $@ = target, $< = primera dependencia, $^ = todas las dependencias

CC = gcc
CFLAGS = -Wall -Wextra -std=c11
BIN = programa

SRC = main.c math_ops.c string_ops.c
OBJ = $(SRC:.c=.o)

all: $(BIN)

$(BIN): $(OBJ)
	@echo "Enlazando: $^ -> $@"
	$(CC) $^ -o $@

# Regla de patrón: cualquier .c -> .o
%.o: %.c
	@echo "Compilando: $< -> $@"
	$(CC) $(CFLAGS) -c $< -o $@

# Dependencias de headers
main.o: math_ops.h string_ops.h
math_ops.o: math_ops.h
string_ops.o: string_ops.h

clean:
	rm -f $(OBJ) $(BIN)

# Mostrar variables (para debug del Makefile)
info:
	@echo "CC     = $(CC)"
	@echo "CFLAGS = $(CFLAGS)"
	@echo "SRC    = $(SRC)"
	@echo "OBJ    = $(OBJ)"
	@echo "BIN    = $(BIN)"

.PHONY: all clean info
