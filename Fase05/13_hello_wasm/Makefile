# Makefile para 13_hello_wasm
# Soporta compilación nativa (gcc) y WebAssembly (emcc).
# Por defecto compila con gcc para desarrollo y debug.
# Usa "make wasm" para compilar con emcc.

CC=gcc
EMCC=emcc
CFLAGS=-Wall -Wextra -std=c11 -g -O0
EMFLAGS=-O2 -std=c11
EJEMPLOS_DIR=ejemplos
EJERCICIOS_DIR=ejercicios

EJEMPLOS=01_hello_wasm 02_variables_y_tipos 03_matematicas 04_bucles_rendimiento \
         05_structs_en_wasm 06_punteros_en_wasm 07_malloc_en_wasm 08_args_main \
         09_formato_salida 10_file_virtual 11_optimizacion_basica 12_sin_filesystem \
         13_emrun 14_custom_shell 15_dual_target

EJERCICIOS=01_compilar_primer_wasm 02_explorar_artefactos 03_benchmark_nativo_vs_wasm \
           04_struct_a_wasm 05_mini_proyecto_wasm

EJEMPLO_BINS=$(addprefix $(EJEMPLOS_DIR)/,$(EJEMPLOS))
EJERCICIO_BINS=$(addprefix $(EJERCICIOS_DIR)/,$(EJERCICIOS))

# Ejemplos que necesitan -lm
NEEDS_MATH=$(EJEMPLOS_DIR)/03_matematicas $(EJEMPLOS_DIR)/05_structs_en_wasm \
           $(EJEMPLOS_DIR)/11_optimizacion_basica $(EJEMPLOS_DIR)/12_sin_filesystem \
           $(EJEMPLOS_DIR)/14_custom_shell $(EJEMPLOS_DIR)/15_dual_target \
           $(EJERCICIOS_DIR)/03_benchmark_nativo_vs_wasm $(EJERCICIOS_DIR)/04_struct_a_wasm

# === Compilación nativa (gcc) ===
all: $(EJEMPLO_BINS) $(EJERCICIO_BINS)

$(NEEDS_MATH): %: %.c
	$(CC) $(CFLAGS) $< -o $@ -lm

$(EJEMPLOS_DIR)/%: $(EJEMPLOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

$(EJERCICIOS_DIR)/%: $(EJERCICIOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

# === Compilación WebAssembly (emcc) ===
wasm:
	@echo "Compilando ejemplos a WebAssembly..."
	@mkdir -p build_wasm
	@for src in $(EJEMPLOS); do \
		echo "  emcc $$src.c"; \
		$(EMCC) $(EMFLAGS) $(EJEMPLOS_DIR)/$$src.c -o build_wasm/$$src.html -lm 2>/dev/null || \
		$(EMCC) $(EMFLAGS) $(EJEMPLOS_DIR)/$$src.c -o build_wasm/$$src.html; \
	done
	@echo "Archivos en build_wasm/. Servir con: python3 -m http.server 8080 -d build_wasm"

clean:
	rm -f $(EJEMPLO_BINS) $(EJERCICIO_BINS)
	rm -rf build_wasm

.PHONY: all wasm clean
