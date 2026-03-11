# Ejemplo 04: Dependencias automáticas de headers con -MMD -MP
# GCC genera archivos .d con las dependencias de cada .o
# Así, si cambias un .h, solo se recompila lo necesario.

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -MMD -MP
BIN = programa

SRC = main.c logger.c
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Incluir las dependencias generadas (si existen)
-include $(DEP)

clean:
	rm -f $(OBJ) $(BIN) $(DEP)

.PHONY: all clean
