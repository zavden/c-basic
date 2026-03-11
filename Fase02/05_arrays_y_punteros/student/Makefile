CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_promedio_array 02_buscar_maximo 03_invertir_array 04_tabla_2d 05_callback_operaciones

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
