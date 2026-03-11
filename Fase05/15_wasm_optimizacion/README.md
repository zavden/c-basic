# 15_wasm_optimizacion — Wasm en Producción

*Flags de optimización, control de memoria, --closure 1, inspección con wasm-objdump, WASI y mini-proyecto de fase.*

## Contenido

### Teoría (`Theory/`)
1. `01_flags_optimizacion.md` — -O0/-O2/-O3/-Os/-Oz: cuándo usar cada uno, comparación práctica
2. `02_closure_y_glue_code.md` — --closure 1, NO_FILESYSTEM, ASSERTIONS=0, reducir glue code
3. `03_control_memoria.md` — TOTAL_MEMORY, ALLOW_MEMORY_GROWTH, STACK_SIZE, diagnosticar problemas
4. `04_inspeccionar_wasm.md` — wasm-objdump, wasm2wat, Chrome DevTools, wasm-opt, twiggy
5. `05_wasi.md` — WebAssembly System Interface, wasmtime, wasmer, modelo de capabilities
6. `06_mini_proyecto_fase.md` — Guía del mini-proyecto: portar C de Fases 2-4 a app web optimizada

### Ejemplos (`ejemplos/`)
15 programas: desde comparación de niveles de optimización hasta un mini-proyecto completo de geometría 2D.

### Ejercicios (`ejercicios/`)
5 retos: comparar flags, reducir tamaño al mínimo, inspeccionar exports, explorar límites de memoria, mini-proyecto de fase.
