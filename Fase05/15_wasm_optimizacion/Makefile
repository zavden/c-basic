# Makefile para 15_wasm_optimizacion
# Ejemplos de optimización, inspección y producción de Wasm.
# Usa "make wasm" para compilar con emcc.
# Algunos ejemplos se compilan con gcc nativo para comparación.

CC=gcc
EMCC=emcc
CFLAGS=-Wall -Wextra -std=c11 -g -O0
EMFLAGS=-Os -std=c11
EJEMPLOS_DIR=ejemplos
EJERCICIOS_DIR=ejercicios

# Ejemplos que compilan con gcc (no usan emscripten.h)
EJEMPLOS_GCC=01_comparar_niveles 02_closure_compiler 03_no_filesystem \
             04_memoria_fija 05_memoria_dinamica 06_stack_size 08_source_maps \
             13_wasm_opt 14_wasi_basico 15_mini_proyecto

# Ejemplos que requieren emscripten.h
EJEMPLOS_EMCC=07_exported_functions 09_wasm_objdump 10_assertions \
              11_wasm_standalone 12_produccion_optima

EJERCICIOS_GCC=01_comparar_flags 02_reducir_tamaño 04_memoria_limites 05_mini_proyecto_fase
EJERCICIOS_EMCC=03_inspeccionar_exports

EJEMPLO_GCC_BINS=$(addprefix $(EJEMPLOS_DIR)/,$(EJEMPLOS_GCC))
EJERCICIO_GCC_BINS=$(addprefix $(EJERCICIOS_DIR)/,$(EJERCICIOS_GCC))

# Ejemplos que necesitan -lm
NEEDS_MATH=$(EJEMPLOS_DIR)/01_comparar_niveles $(EJEMPLOS_DIR)/02_closure_compiler \
           $(EJEMPLOS_DIR)/03_no_filesystem $(EJEMPLOS_DIR)/08_source_maps \
           $(EJEMPLOS_DIR)/13_wasm_opt $(EJEMPLOS_DIR)/15_mini_proyecto \
           $(EJERCICIOS_DIR)/01_comparar_flags $(EJERCICIOS_DIR)/02_reducir_tamaño \
           $(EJERCICIOS_DIR)/05_mini_proyecto_fase

# === Compilación nativa (gcc) — para test y comparación ===
all: $(EJEMPLO_GCC_BINS) $(EJERCICIO_GCC_BINS)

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
	@for src in $(EJEMPLOS_GCC) $(EJEMPLOS_EMCC); do \
		echo "  emcc $$src.c"; \
		$(EMCC) $(EMFLAGS) $(EJEMPLOS_DIR)/$$src.c -o build_wasm/$$src.html -lm \
			-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" -s NO_EXIT_RUNTIME=1 2>/dev/null || \
		$(EMCC) $(EMFLAGS) $(EJEMPLOS_DIR)/$$src.c -o build_wasm/$$src.html -lm 2>/dev/null || \
		echo "    (skipped)"; \
	done
	@echo ""
	@echo "Compilando ejercicios..."
	@for src in $(EJERCICIOS_GCC) $(EJERCICIOS_EMCC); do \
		echo "  emcc $$src.c"; \
		$(EMCC) $(EMFLAGS) $(EJERCICIOS_DIR)/$$src.c -o build_wasm/$$src.html -lm \
			-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" -s NO_EXIT_RUNTIME=1 2>/dev/null || \
		$(EMCC) $(EMFLAGS) $(EJERCICIOS_DIR)/$$src.c -o build_wasm/$$src.html -lm 2>/dev/null || \
		echo "    (skipped)"; \
	done
	@echo ""
	@echo "Archivos en build_wasm/. Servir con: python3 -m http.server 8080 -d build_wasm"

clean:
	rm -f $(EJEMPLO_GCC_BINS) $(EJERCICIO_GCC_BINS)
	rm -rf build_wasm

.PHONY: all wasm clean
