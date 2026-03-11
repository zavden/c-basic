CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_tarjeta_presentacion 02_arte_ascii 03_reparar_codigo

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
