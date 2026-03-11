# Ejemplo 12: Estructura src/ + include/
# -Iinclude/ le dice a gcc dónde buscar los .h

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
BIN = programa

SRC = src/main.c src/app.c
OBJ = $(SRC:.c=.o)

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $^ -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(BIN)

.PHONY: all clean
