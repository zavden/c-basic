CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_malloc_basico 02_array_dinamico 03_calloc_ceros 04_realloc_crecer 05_liberar_memoria 06_memory_leak 07_double_free 08_use_after_free 09_string_dinamico 10_patron_seguro_completo 11_array_crece_dinamico 12_array_strings_heap 13_matriz_dinamica 14_valgrind_ejemplo 15_resumen_heap

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
