CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g -O0
EJEMPLOS_DIR=ejemplos
EJERCICIOS_DIR=ejercicios

EJEMPLOS=01_primer_gdb 02_breakpoints 03_step_vs_next 04_print_variables 05_print_punteros 06_print_structs 07_segfault_null 08_segfault_array 09_bug_logico 10_bucle_infinito 11_watchpoints 12_break_condicional 13_multi_archivo_debug 14_backtrace_profundo 15_sesion_completa

EJERCICIOS=01_encontrar_segfault 02_corregir_bug_logico 03_inspeccionar_memoria 04_depurar_lista 05_sesion_completa

EJEMPLO_BINS=$(addprefix $(EJEMPLOS_DIR)/,$(EJEMPLOS))
EJERCICIO_BINS=$(addprefix $(EJERCICIOS_DIR)/,$(EJERCICIOS))

all: $(EJEMPLO_BINS) $(EJERCICIO_BINS)

$(EJEMPLOS_DIR)/13_multi_archivo_debug: $(EJEMPLOS_DIR)/13_multi_archivo_debug.c
	$(CC) $(CFLAGS) $< -o $@ -lm

$(EJEMPLOS_DIR)/%: $(EJEMPLOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

$(EJERCICIOS_DIR)/%: $(EJERCICIOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(EJEMPLO_BINS) $(EJERCICIO_BINS)

.PHONY: all clean
