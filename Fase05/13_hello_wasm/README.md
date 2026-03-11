# 13_hello_wasm — Emscripten Toolkit

*Primer contacto con WebAssembly: compilar C con Emscripten para ejecutarlo en el navegador.*

## Contenido

### Teoría (`Theory/`)
1. `01_que_es_webassembly.md` — Qué es Wasm, historia, comparación con JS, relación con C
2. `02_instalar_emscripten.md` — emsdk: instalación, verificación, herramientas incluidas
3. `03_emcc_vs_gcc.md` — Diferencias entre emcc y gcc, flags compartidos y exclusivos, pipeline
4. `04_artefactos_generados.md` — Los 3 archivos (.wasm, .js, .html), modos de salida, inspección
5. `05_servir_localmente.md` — Servidor local, emrun, DevTools, MIME types, flujo de trabajo
6. `06_limitaciones_y_sandbox.md` — Sandbox, memoria lineal, filesystem virtual, qué funciona y qué no

### Ejemplos (`ejemplos/`)
15 programas: desde Hello World en Wasm hasta dual-target gcc+emcc, pasando por tipos, math, structs, punteros, malloc, filesystem virtual, optimización y shell personalizado.

### Ejercicios (`ejercicios/`)
5 retos: compilar primer Wasm, explorar artefactos, benchmark nativo vs Wasm, portar structs, mini-proyecto completo.
