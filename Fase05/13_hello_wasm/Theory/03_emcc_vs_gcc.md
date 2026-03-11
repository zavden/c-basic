# emcc vs gcc: Diferencias Clave

## Mismo código fuente, distinto target

```bash
# Nativo: genera ejecutable para tu CPU
gcc programa.c -o programa
./programa

# Web: genera .wasm + .js + .html para el navegador
emcc programa.c -o programa.html
# abrir en navegador via servidor local
```

El mismo archivo `.c` compila con ambos. Esa es la gracia.

## Comparación detallada

| Aspecto | `gcc` | `emcc` |
|---------|-------|--------|
| **Output** | Ejecutable nativo (ELF) | `.wasm` + `.js` + `.html` |
| **Ejecutar** | `./programa` | Navegador web |
| **CPU target** | x86, ARM, etc. | WebAssembly VM |
| **SO target** | Linux, macOS, etc. | Navegador (sandbox) |
| **Acceso a archivos** | Sí (`fopen`, `fread`) | Virtual filesystem o preload |
| **Acceso a red** | Sí (sockets) | Solo via APIs web (fetch) |
| **Threads** | pthreads nativos | Web Workers (limitado) |
| **printf** | stdout (terminal) | `console.log` (DevTools) |
| **malloc/free** | Heap del SO | Memoria lineal de Wasm |
| **Velocidad compilación** | Rápida | Más lenta (pasa por LLVM→Wasm) |
| **Velocidad ejecución** | Nativa | ~80-95% de nativa |

## Flags compartidos

Muchos flags de gcc funcionan igual en emcc:

```bash
# Ambos entienden estos flags
-Wall -Wextra -std=c11    # Warnings y estándar
-O0 -O2 -O3 -Os           # Niveles de optimización
-g                          # Info de debug
-I./include                # Include paths
-D DEFINE_NAME             # Defines del preprocesador
```

## Flags exclusivos de emcc

```bash
# Formato de salida (determina qué se genera)
emcc programa.c -o programa.html   # HTML + JS + Wasm
emcc programa.c -o programa.js     # JS + Wasm (sin HTML)
emcc programa.c -o programa.wasm   # Solo Wasm (standalone)

# Memoria
-s TOTAL_MEMORY=67108864           # 64 MB de memoria
-s ALLOW_MEMORY_GROWTH=1           # Permitir crecer dinámicamente

# Exportar funciones para JS
-s EXPORTED_FUNCTIONS="['_main','_mi_funcion']"
-s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']"

# Modularizar
-s MODULARIZE=1
-s EXPORT_NAME="createModule"

# Optimización de tamaño del glue code
--closure 1

# Filesystem
--preload-file assets/             # Empaquetar archivos
-s NO_FILESYSTEM=1                 # Deshabilitar FS virtual (reduce tamaño)
```

## Pipeline de compilación

```
gcc:
  programa.c → preprocessor → compiler → assembler → linker → programa (ELF)

emcc:
  programa.c → Clang frontend → LLVM IR → wasm-backend → .wasm
                                         → glue code   → .js
                                         → shell        → .html
```

## ¿Cuándo usar cada uno?

| Situación | Usar |
|-----------|------|
| Desarrollo y debug | `gcc` + GDB/Valgrind |
| Test rápido de lógica | `gcc` |
| Ejecutar en navegador | `emcc` |
| Rendimiento en la web | `emcc -O2` o `-O3` |
| Tamaño mínimo para web | `emcc -Os` o `-Oz` |

**Flujo recomendado**: desarrollar y depurar con `gcc` (Fases 1-4), luego compilar con `emcc` para la web.
