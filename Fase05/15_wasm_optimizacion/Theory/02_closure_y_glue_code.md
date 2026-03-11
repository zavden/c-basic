# --closure 1 y Reducción del Glue Code

## El problema del glue code

Cuando compilas con `emcc`, el archivo `.js` generado (glue code) puede ser bastante grande:

```
programa.wasm   ~15 KB   ← tu código compilado
programa.js    ~120 KB   ← glue code de Emscripten
programa.html  ~100 KB   ← shell HTML
```

El `.js` es el más grande porque incluye:
- Código para cargar el `.wasm`
- Implementación del filesystem virtual
- Wrappers para `printf`, `malloc`, etc.
- Código de inicialización del runtime
- Código de compatibilidad entre navegadores
- Funciones helper que quizás no uses

## --closure 1: Closure Compiler

Google Closure Compiler analiza y minifica el JavaScript:

```bash
# Sin Closure:
emcc programa.c -o programa.js -Os
ls -lh programa.js    # ~120 KB

# Con Closure:
emcc programa.c -o programa.js -Os --closure 1
ls -lh programa.js    # ~40-60 KB
```

¿Qué hace Closure Compiler?
- **Elimina código muerto**: funciones JS que nunca se llaman.
- **Minifica**: renombra variables, elimina espacios.
- **Inline**: expande funciones pequeñas.
- **Optimiza**: simplifica expresiones, elimina código inalcanzable.

## Requisitos

Closure Compiler necesita Java instalado:

```bash
# Verificar
java -version

# Si no está instalado (Debian/Ubuntu)
sudo apt install default-jre
```

## Precauciones con --closure 1

Closure Compiler puede romper cosas si:
- Accedes a propiedades de `Module` por string (ej: `Module['ccall']`).
- Defines propiedades externas que Closure no conoce.

Para evitar problemas, siempre lista los métodos que exportas:

```bash
emcc programa.c -o programa.js -Os --closure 1 \
  -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']"
```

## Otras formas de reducir tamaño

### 1. Deshabilitar filesystem

Si tu programa no usa `fopen`/`fread`:

```bash
emcc programa.c -o programa.js -s NO_FILESYSTEM=1
# Ahorra ~20-30 KB en el .js
```

### 2. Deshabilitar excepciones C++

```bash
emcc programa.c -o programa.js -s DISABLE_EXCEPTION_CATCHING=1
# Por defecto ya está deshabilitado en C, pero si compilas C++
```

### 3. Modo standalone (sin runtime)

```bash
emcc programa.c -o programa.wasm --no-entry
# Solo genera .wasm, sin .js ni .html
# Tú manejas todo desde JavaScript con la API WebAssembly
```

### 4. Eliminar asserts

```bash
emcc programa.c -o programa.js -s ASSERTIONS=0
# Elimina verificaciones de debug (reducción menor)
```

## Tabla resumen de reducción

| Técnica | Ahorro típico |
|---------|---------------|
| `-Os` vs `-O0` | 50-70% del .wasm |
| `--closure 1` | 40-60% del .js |
| `NO_FILESYSTEM=1` | 20-30 KB del .js |
| `ASSERTIONS=0` | 5-10 KB del .js |
| Combinación total | 60-80% del total |

## Ejemplo producción óptima

```bash
emcc programa.c -o programa.js \
  -Os \
  --closure 1 \
  -s NO_FILESYSTEM=1 \
  -s ASSERTIONS=0 \
  -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
  -s EXPORTED_FUNCTIONS="['_main','_mi_funcion']"
```
