# 📌 ROADMAP FASE 05: El Puente a la Web — WebAssembly con Emscripten

**Objetivo de la Fase**: Tomar el código C ya dominado y ejecutarlo en el navegador web usando Emscripten y WebAssembly. Esta fase conecta la programación de sistemas con el entorno web moderno, y sirve como puente directo entre C nativo y aplicaciones interactivas en navegador.

---

## 📂 Módulo 13: `13_hello_wasm`
*Primer contacto con Emscripten: compilar C a `.wasm`, `.js` y `.html`.*

### 1. 📖 Teoría (`Theory/`)
- `01_que_es_webassembly.md`: Qué es Wasm, historia (asm.js → Wasm), comparación con JS, relación con C (punteros = offsets).
- `02_instalar_emscripten.md`: emsdk: git clone, install, activate, source, verificación, herramientas (emcc, emrun).
- `03_emcc_vs_gcc.md`: Flags compartidos vs exclusivos, pipeline (Clang → LLVM IR → .wasm), cuándo usar cada uno.
- `04_artefactos_generados.md`: .wasm (bytecode), .js (glue code), .html (shell). Modos de salida, inspección con wabt.
- `05_servir_localmente.md`: python3 http.server, emrun, Node.js, MIME types, flujo de trabajo, script de conveniencia.
- `06_limitaciones_y_sandbox.md`: Sandbox de seguridad, memoria lineal, filesystem virtual, qué funciona y qué no en Wasm.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
1. `01_hello_wasm.c`: Hola Mundo en Wasm, primer compilación con emcc.
2. `02_variables_y_tipos.c`: Tipos de C en Wasm (i32, f32, f64), sizeof en ambas plataformas.
3. `03_matematicas.c`: math.h completo en Wasm (trig, log, potencias, distancia 2D).
4. `04_bucles_rendimiento.c`: Benchmark: serie armónica y Leibniz π, medir clock().
5. `05_structs_en_wasm.c`: Structs y funciones sobre Vec2/Particula en Wasm.
6. `06_punteros_en_wasm.c`: Punteros como offsets de 32 bits, aritmética, swap, invertir array.
7. `07_malloc_en_wasm.c`: malloc/realloc/free sobre memoria lineal, array dinámico.
8. `08_args_main.c`: argc/argv en Wasm con emrun.
9. `09_formato_salida.c`: printf formatos, tabla ASCII, stderr.
10. `10_file_virtual.c`: Filesystem virtual de Emscripten, fopen/fread, --preload-file.
11. `11_optimizacion_basica.c`: Comparar -O0/-O2/-Os/-Oz con benchmark Mandelbrot.
12. `12_sin_filesystem.c`: -s NO_FILESYSTEM=1 para binario más pequeño, números complejos.
13. `13_emrun.c`: Usar emrun para servir y capturar stdout en terminal.
14. `14_custom_shell.c` + `14_shell.html`: Shell HTML personalizado con --shell-file.
15. `15_dual_target.c`: Mismo código con gcc y emcc, #ifdef __EMSCRIPTEN__, polígono regular.

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_compilar_primer_wasm.c`: Compilar, servir y verificar primer programa en el navegador.
- `02_explorar_artefactos.c`: Compilar en 3 modos, comparar tamaños, inspeccionar exports.
- `03_benchmark_nativo_vs_wasm.c`: Medir y comparar rendimiento floats/enteros/memoria entre gcc y emcc.
- `04_struct_a_wasm.c`: Portar programa de esferas 3D a Wasm, verificar resultados idénticos.
- `05_mini_proyecto_wasm.c`: Proyecto libre dual-target con structs, malloc y 3+ funciones.

---

## 📂 Módulo 14: `14_js_c_interop`
*C y JavaScript se comunican: exports, ccall/cwrap, EM_JS, EM_ASM y memoria lineal.*

### 1. 📖 Teoría (`Theory/`)
- `01_exportar_funciones.md`: EMSCRIPTEN_KEEPALIVE, EXPORTED_FUNCTIONS, Module._funcion(), ccall vs cwrap vs directo.
- `02_ccall_y_cwrap.md`: ccall (llamada única) vs cwrap (wrapper reutilizable), tipos soportados, onRuntimeInitialized.
- `03_em_js_y_em_asm.md`: EM_ASM (inline), EM_ASM_INT/DOUBLE, EM_JS (función con nombre), UTF8ToString, parámetros $0/$1.
- `04_memoria_lineal.md`: HEAP8/HEAPU8/HEAP32/HEAPF32/HEAPF64, leer/escribir arrays y structs desde JS, alineación.
- `05_malloc_free_desde_js.md`: Patrón _malloc→set→call→read→_free, pasar arrays/strings, errores comunes.
- `06_modularize_y_es6.md`: MODULARIZE, EXPORT_NAME, EXPORT_ES6, factory function, múltiples módulos, integración web.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
1. `01_keepalive_basico.c`: Exportar funciones con EMSCRIPTEN_KEEPALIVE, probar desde consola.
2. `02_ccall_basico.c`: Module.ccall() con distintos tipos, es_primo, celsius_a_fahrenheit.
3. `03_cwrap_wrapper.c`: Module.cwrap() para crear wrappers reutilizables (distancia, área, fibonacci).
4. `04_em_asm.c`: EM_ASM inline: alert, window.innerWidth, Math.random, DOM, parámetros.
5. `05_em_js.c`: EM_JS: funciones JS con nombre, hora, random, botones DOM, prompt.
6. `06_strings_interop.c`: Pasar strings C↔JS: saludar, vocales, mayúsculas, invertir.
7. `07_heap_lectura.c`: Leer arrays int/float/double de C desde JS via HEAP32/HEAPF32/HEAPF64.
8. `08_heap_escritura.c`: Escribir datos desde JS a buffer C, procesar_buffer, llenar_con_cuadrados.
9. `09_malloc_desde_js.c`: Patrón completo _malloc→set→call→free, transformar array con retorno.
10. `10_struct_interop.c`: Leer/escribir structs (Punto) desde JS conociendo offsets del layout.
11. `11_callback_js_a_c.c`: Botones HTML que llaman funciones C (contador interactivo).
12. `12_dom_desde_c.c`: Generar tabla HTML completa desde C con EM_JS (createElement, innerHTML).
13. `13_modularize.c` + `13_modularize.html`: MODULARIZE con factory function y HTML personalizado.
14. `14_array_bidireccional.c`: Enviar señal JS→C, filtro paso-bajo en C, leer resultado en JS.
15. `15_interop_completo.c`: Calculadora de vectores con UI interactiva (inputs, botón, resultado).

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_exportar_calculadora.c`: Implementar 4 operaciones, exportar con KEEPALIVE, probar ccall y cwrap.
- `02_em_js_dom.c`: Crear título, lista, botón y hora en el DOM usando EM_JS.
- `03_heap_array.c`: Ordenar, buscar y calcular estadísticas de arrays pasados via HEAP.
- `04_string_procesador.c`: Cifrado César, contar palabras, palíndromo — strings entre C y JS.
- `05_mini_app_interactiva.c`: Proyecto libre: app web con lógica en C y UI en JS.

---

## 📂 Módulo 15: `15_wasm_optimizacion`
*Wasm para producción: optimización, tamaño, memoria, inspección y mini-proyecto final.*

### 1. 📖 Teoría (`Theory/`)
- `01_flags_optimizacion.md`: -O0/-O2/-O3/-Os/-Oz, comparación práctica, cuándo usar cada uno, debug con -g4.
- `02_closure_y_glue_code.md`: --closure 1, NO_FILESYSTEM, ASSERTIONS=0, standalone, tabla de reducción.
- `03_control_memoria.md`: TOTAL_MEMORY/INITIAL_MEMORY, ALLOW_MEMORY_GROWTH, MAXIMUM_MEMORY, STACK_SIZE, diagnóstico.
- `04_inspeccionar_wasm.md`: wasm-objdump (secciones, exports, imports), wasm2wat, Chrome DevTools, wasm-opt, twiggy.
- `05_wasi.md`: WASI concepto, wasmtime/wasmer/wasm3, modelo de capabilities, compilar con wasi-sdk.
- `06_mini_proyecto_fase.md`: Guía del mini-proyecto: ideas, estructura, Makefile, checklist, flujo de trabajo.

### 2. 💻 Ejemplos Guiados (`ejemplos/`)
1. `01_comparar_niveles.c`: Benchmark con 5 niveles de optimización, comparar tiempos y tamaños.
2. `02_closure_compiler.c`: --closure 1 para reducir glue code JS, fórmulas BBP y Taylor.
3. `03_no_filesystem.c`: -s NO_FILESYSTEM=1, Mandelbrot ASCII art sin archivos.
4. `04_memoria_fija.c`: INITIAL_MEMORY, probar alocaciones de distintos tamaños.
5. `05_memoria_dinamica.c`: ALLOW_MEMORY_GROWTH=1, observar crecimiento bajo demanda.
6. `06_stack_size.c`: STACK_SIZE, recursión profunda, VLA en stack.
7. `07_exported_functions.c`: EXPORTED_FUNCTIONS explícito vs KEEPALIVE, dead code elimination.
8. `08_source_maps.c`: -g4 para debuggear C en Chrome DevTools, breakpoints en código C.
9. `09_wasm_objdump.c`: Inspeccionar .wasm con wasm-objdump, ver exports/imports, wasm2wat.
10. `10_assertions.c`: ASSERTIONS=1 (desarrollo) vs ASSERTIONS=0 (producción).
11. `11_wasm_standalone.c`: Compilar Wasm standalone sin glue code, WASI con wasmtime.
12. `12_produccion_optima.c`: Todos los flags juntos: -Os --closure 1 NO_FILESYSTEM ASSERTIONS=0.
13. `13_wasm_opt.c`: Post-optimizar con wasm-opt (binaryen), integral de Simpson.
14. `14_wasi_basico.c`: WASI: ejecutar Wasm fuera del navegador, cifrado César triple-target.
15. `15_mini_proyecto.c`: Geometría 2D completa: polígonos regulares, convergencia a círculo.

### 3. 🎯 Ejercicios (`ejercicios/`)
- `01_comparar_flags.c`: Compilar con 5 niveles + closure, llenar tabla de tiempos y tamaños.
- `02_reducir_tamaño.c`: Aplicar optimizaciones una por una, medir reducción acumulada.
- `03_inspeccionar_exports.c`: wasm-objdump, wasm2wat, identificar funciones en WAT.
- `04_memoria_limites.c`: Explorar límites con default/64MB/growth/growth+limit.
- `05_mini_proyecto_fase.c`: Proyecto libre: portar código de Fases 2-4 a app web optimizada.

---

## 🗂️ Estructura de cada módulo

```text
0N_nombre_modulo/
├── README.md
├── Theory/
│   ├── 01_tema.md
│   └── ...
├── ejemplos/
│   ├── 01_ejemplo.c
│   ├── 01_index.html
│   └── ...
├── ejercicios/
│   ├── 01_ejercicio.c
│   └── ...
├── soluciones/
│   └── .gitkeep
└── Makefile
```

**Nota**: En esta fase algunos ejemplos incluirán archivos `.html`, `.js`, `.css` y scripts de build, además del código C y los artefactos generados por Emscripten.
