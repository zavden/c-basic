CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_calculadora_basica 02_conversor_temperaturas 03_intercambio_variables 04_manipulador_bits

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
