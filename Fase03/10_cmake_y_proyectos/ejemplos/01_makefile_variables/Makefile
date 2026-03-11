# Ejemplo 01: Makefile con variables
# Variables para no repetir flags y nombres

CC = gcc
CFLAGS = -Wall -Wextra -std=c11
BIN = programa

SRC = main.c utils.c
OBJ = $(SRC:.c=.o)

# Target por defecto
all: $(BIN)

# Enlazar: unir todos los .o en un ejecutable
$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN)

# Compilar cada .c a .o (compilación separada)
%.o: %.c utils.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BIN)

.PHONY: all clean
