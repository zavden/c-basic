CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_adivina_numero 02_calculadora_menu 03_secuencia_fibonacci 04_dibujar_figuras 05_validador_contrasenas

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
