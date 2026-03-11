# Makefile para 14_js_c_interop
# Este módulo usa emscripten (emcc). No compila con gcc nativo
# porque depende de <emscripten.h>.
# Usa "make wasm" para compilar con emcc.

EMCC=emcc
EMFLAGS=-O2 -std=c11
EJEMPLOS_DIR=ejemplos
EJERCICIOS_DIR=ejercicios

EJEMPLOS=01_keepalive_basico 02_ccall_basico 03_cwrap_wrapper 04_em_asm \
         05_em_js 06_strings_interop 07_heap_lectura 08_heap_escritura \
         09_malloc_desde_js 10_struct_interop 11_callback_js_a_c 12_dom_desde_c \
         14_array_bidireccional 15_interop_completo

EJERCICIOS=01_exportar_calculadora 02_em_js_dom 03_heap_array \
           04_string_procesador 05_mini_app_interactiva

COMMON_FLAGS=-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" -s NO_EXIT_RUNTIME=1

# Ejemplos que necesitan -lm
NEEDS_MATH=03_cwrap_wrapper 10_struct_interop 12_dom_desde_c 14_array_bidireccional 15_interop_completo

# === Compilación WebAssembly (emcc) ===
wasm:
	@echo "Compilando ejemplos a WebAssembly..."
	@mkdir -p build_wasm
	@for src in $(EJEMPLOS); do \
		echo "  emcc $$src.c"; \
		$(EMCC) $(EMFLAGS) $(COMMON_FLAGS) $(EJEMPLOS_DIR)/$$src.c -o build_wasm/$$src.html -lm 2>/dev/null || \
		$(EMCC) $(EMFLAGS) $(COMMON_FLAGS) $(EJEMPLOS_DIR)/$$src.c -o build_wasm/$$src.html; \
	done
	@echo ""
	@echo "Compilando 13_modularize como módulo..."
	$(EMCC) $(EMFLAGS) $(COMMON_FLAGS) -s MODULARIZE=1 -s EXPORT_NAME="createMathLib" \
		$(EJEMPLOS_DIR)/13_modularize.c -o build_wasm/13_lib.js -lm
	cp $(EJEMPLOS_DIR)/13_modularize.html build_wasm/13_modularize.html
	@echo ""
	@echo "Compilando ejercicios..."
	@for src in $(EJERCICIOS); do \
		echo "  emcc $$src.c"; \
		$(EMCC) $(EMFLAGS) $(COMMON_FLAGS) $(EJERCICIOS_DIR)/$$src.c -o build_wasm/$$src.html -lm 2>/dev/null || \
		$(EMCC) $(EMFLAGS) $(COMMON_FLAGS) $(EJERCICIOS_DIR)/$$src.c -o build_wasm/$$src.html; \
	done
	@echo ""
	@echo "Archivos en build_wasm/. Servir con: python3 -m http.server 8080 -d build_wasm"

all:
	@echo "Este modulo requiere emcc (Emscripten). Usa: make wasm"

clean:
	rm -rf build_wasm

.PHONY: all wasm clean
