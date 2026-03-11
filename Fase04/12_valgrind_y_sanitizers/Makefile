CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g -O0
SAN_FLAGS=-fsanitize=address,undefined -fno-omit-frame-pointer
EJEMPLOS_DIR=ejemplos
EJERCICIOS_DIR=ejercicios

EJEMPLOS=01_memory_leak_basico 02_invalid_read_write 03_use_after_free 04_double_free 05_uninitialized_value 06_leak_en_bucle 07_asan_heap_overflow 08_asan_stack_overflow 09_ubsan_integer_overflow 10_ubsan_division_cero 11_leak_en_struct 12_asan_y_ubsan_juntos 13_valgrind_limpio 14_patron_init_destroy 15_flujo_completo

EJERCICIOS=01_encontrar_leaks 02_invalid_access 03_ubsan_bugs 04_init_destroy 05_flujo_profesional

EJEMPLO_BINS=$(addprefix $(EJEMPLOS_DIR)/,$(EJEMPLOS))
EJERCICIO_BINS=$(addprefix $(EJERCICIOS_DIR)/,$(EJERCICIOS))

# Ejemplos que necesitan -lm
NEEDS_MATH=$(EJEMPLOS_DIR)/15_flujo_completo $(EJERCICIOS_DIR)/05_flujo_profesional

all: $(EJEMPLO_BINS) $(EJERCICIO_BINS)

$(NEEDS_MATH): %: %.c
	$(CC) $(CFLAGS) $< -o $@ -lm

$(EJEMPLOS_DIR)/%: $(EJEMPLOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

$(EJERCICIOS_DIR)/%: $(EJERCICIOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

# Compilar con sanitizers
sanitize: CFLAGS += $(SAN_FLAGS)
sanitize: LDFLAGS += $(SAN_FLAGS)
sanitize: all

clean:
	rm -f $(EJEMPLO_BINS) $(EJERCICIO_BINS)

.PHONY: all sanitize clean
