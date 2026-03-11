CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_contar_vocales 02_palindromo_simple 03_concatenador_seguro 04_normalizar_minusculas

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
