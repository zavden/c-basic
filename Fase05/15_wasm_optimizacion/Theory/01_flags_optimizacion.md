# Flags de Optimización de Emscripten

## Los niveles de optimización

Emscripten usa los mismos flags de optimización que GCC/Clang, pero el efecto es diferente porque el target es WebAssembly:

| Flag | Efecto | Tamaño .wasm | Velocidad | Cuándo usar |
|------|--------|-------------|-----------|-------------|
| `-O0` | Sin optimizar | Grande | Lenta | Desarrollo y debug |
| `-O1` | Optimización básica | Mediano | Moderada | Rara vez |
| `-O2` | Optimización balanceada | Pequeño | Rápida | **Producción general** |
| `-O3` | Optimización máxima | Mediano | Muy rápida | Velocidad crítica |
| `-Os` | Optimizar tamaño | Muy pequeño | Rápida | **Ancho de banda limitado** |
| `-Oz` | Tamaño mínimo absoluto | Mínimo | Moderada | Móviles, conexiones lentas |

## Comparación práctica

```bash
# Compilar el mismo programa con cada nivel
emcc programa.c -o prog_O0.html -O0
emcc programa.c -o prog_O2.html -O2
emcc programa.c -o prog_O3.html -O3
emcc programa.c -o prog_Os.html -Os
emcc programa.c -o prog_Oz.html -Oz

# Comparar tamaños
ls -lh prog_*.wasm
```

Ejemplo de resultados típicos (programa mediano):

```
prog_O0.wasm   45 KB
prog_O2.wasm   18 KB
prog_O3.wasm   22 KB   ← más grande que O2 por loop unrolling
prog_Os.wasm   12 KB
prog_Oz.wasm    9 KB
```

## ¿Por qué -O3 puede ser más grande que -O2?

`-O3` activa optimizaciones agresivas como:
- **Loop unrolling**: desenrollar bucles para menos saltos, pero más código.
- **Inline agresivo**: copiar funciones en cada call site.
- **Vectorización**: instrucciones SIMD (si están habilitadas).

Más código = más rápido (menos saltos) pero más grande.

## -Os vs -Oz

| Aspecto | `-Os` | `-Oz` |
|---------|-------|-------|
| Inline | Moderado | Mínimo |
| Loop unrolling | No | No |
| Velocidad | Buena (~O2) | Algo menor |
| Tamaño | Pequeño | **Mínimo** |
| Caso de uso | Producción web | Móviles, 3G |

## Debug con -O0

```bash
# Para desarrollo: sin optimizar, con source maps
emcc programa.c -o programa.html -O0 -g4

# -g4 genera source maps: puedes debuggear C en Chrome DevTools
# Chrome > F12 > Sources > verás tu código .c original
```

Con `-O0 -g4`, Chrome DevTools te muestra el código C fuente y puedes poner breakpoints, inspeccionar variables, etc.

## Recomendación

```bash
# Desarrollo
emcc programa.c -o programa.html -O0 -g

# Producción (balance velocidad/tamaño)
emcc programa.c -o programa.html -O2

# Producción (tamaño mínimo)
emcc programa.c -o programa.html -Os --closure 1

# Benchmark (velocidad máxima)
emcc programa.c -o programa.html -O3
```
