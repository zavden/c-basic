CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_duplicar_numero 02_swap_manual 03_maximo_por_referencia 04_validador_puntero_null

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
