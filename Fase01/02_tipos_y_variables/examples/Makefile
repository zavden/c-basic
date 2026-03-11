CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_declarar_enteros 02_declarar_flotantes 03_sizeof_tipos 04_uso_stdint 05_constantes 06_aritmetica 07_modulo_resto 08_incremento_decremento 09_operadores_relacionales 10_operadores_logicos 11_operadores_bits_and_or 12_operadores_bits_shift 13_formato_printf 14_lectura_scanf 15_casting_tipos

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
