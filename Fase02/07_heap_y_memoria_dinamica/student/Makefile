CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_array_dinamico_usuario 02_promedio_heap 03_redimensionar_lista 04_string_heap 05_liberacion_segura

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
