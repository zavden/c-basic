# 14_js_c_interop — C habla con JavaScript

*Exportar funciones C, llamarlas desde JS con ccall/cwrap, manipular el DOM con EM_JS/EM_ASM, y compartir memoria via HEAP.*

## Contenido

### Teoría (`Theory/`)
1. `01_exportar_funciones.md` — EMSCRIPTEN_KEEPALIVE, EXPORTED_FUNCTIONS, Module._funcion()
2. `02_ccall_y_cwrap.md` — ccall (llamada única) vs cwrap (wrapper reutilizable), tipos, onRuntimeInitialized
3. `03_em_js_y_em_asm.md` — JavaScript inline desde C, EM_ASM_INT/DOUBLE, EM_JS con UTF8ToString
4. `04_memoria_lineal.md` — HEAP8/HEAP32/HEAPF32/HEAPF64, leer/escribir datos y structs desde JS
5. `05_malloc_free_desde_js.md` — Patrón _malloc→copiar→llamar→leer→_free, pasar arrays y strings
6. `06_modularize_y_es6.md` — MODULARIZE, EXPORT_NAME, módulos ES6, factory function, integración web

### Ejemplos (`ejemplos/`)
15 programas: desde KEEPALIVE básico hasta una calculadora de vectores interactiva con UI web completa.

### Ejercicios (`ejercicios/`)
5 retos: calculadora exportada, DOM con EM_JS, arrays via HEAP, procesador de strings, mini-app interactiva.
