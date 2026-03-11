# Ejemplo 03: Header guards — múltiples headers que se incluyen entre sí
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
BIN = programa

SRC = main.c vector.c color.c particula.c
OBJ = $(SRC:.c=.o)

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $^ -o $@ -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Dependencias de headers
main.o: vector.h color.h particula.h
vector.o: vector.h
color.o: color.h
particula.o: particula.h vector.h color.h

clean:
	rm -f $(OBJ) $(BIN)

.PHONY: all clean
