# Exportar Funciones C a JavaScript

## El concepto

Cuando compilas C a Wasm, por defecto solo se ejecuta `main()`. Pero puedes **exportar** funciones C individuales para que JavaScript las llame directamente.

```
C (Wasm)                    JavaScript (navegador)
────────────                ──────────────────────
int sumar(int a, int b)  →  Module.ccall('sumar', ...)
float calcular(float x)  →  Module._calcular(x)
void procesar(int *buf)  →  Module._procesar(ptr)
```

## EMSCRIPTEN_KEEPALIVE

Sin esta marca, el compilador puede eliminar funciones que no se llaman desde `main()` (dead code elimination):

```c
#include <emscripten.h>

// Sin KEEPALIVE: el compilador puede eliminar esta función
int sumar(int a, int b) { return a + b; }

// Con KEEPALIVE: la función se preserva y se exporta
EMSCRIPTEN_KEEPALIVE
int multiplicar(int a, int b) { return a * b; }
```

## Flags de compilación

```bash
emcc programa.c -o programa.js \
  -s EXPORTED_FUNCTIONS="['_main','_sumar','_multiplicar']" \
  -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']"
```

- **`EXPORTED_FUNCTIONS`**: lista de funciones C a exportar. Nota el prefijo `_` (convención de Emscripten).
- **`EXPORTED_RUNTIME_METHODS`**: habilitar `ccall` y `cwrap` en el objeto `Module`.

Si usas `EMSCRIPTEN_KEEPALIVE`, no necesitas `EXPORTED_FUNCTIONS` para esas funciones.

## Llamar desde JavaScript

### Método 1: `Module._funcion()` (directo)

```javascript
// Funciones que solo usan números (int, float, double)
const resultado = Module._sumar(3, 7);  // → 10
```

Solo funciona con parámetros numéricos simples. No funciona con strings ni structs.

### Método 2: `Module.ccall()` (llamada única)

```javascript
const resultado = Module.ccall(
  'sumar',                    // nombre de la función C (sin _)
  'number',                   // tipo de retorno
  ['number', 'number'],       // tipos de parámetros
  [3, 7]                      // valores
);
// resultado = 10
```

### Método 3: `Module.cwrap()` (wrapper reutilizable)

```javascript
const sumar = Module.cwrap(
  'sumar',                    // nombre de la función C
  'number',                   // tipo de retorno
  ['number', 'number']        // tipos de parámetros
);

// Ahora 'sumar' es una función JavaScript normal
console.log(sumar(3, 7));     // → 10
console.log(sumar(100, 200)); // → 300
```

## ccall vs cwrap

| Aspecto | `ccall` | `cwrap` |
|---------|---------|---------|
| Uso | Llamada única | Crea wrapper reutilizable |
| Retorno | El resultado directo | Una función JavaScript |
| Cuándo usar | Llamar una vez | Llamar muchas veces |

## Tipos soportados

| Tipo ccall/cwrap | Tipo C |
|-----------------|--------|
| `'number'` | `int`, `float`, `double` |
| `'string'` | `char*` (solo lectura) |
| `'boolean'` | `int` (0 o 1) |
| `null` | `void` (sin retorno) |

## Flujo completo

```bash
# 1. Escribir C con funciones exportadas
# 2. Compilar
emcc lib.c -o lib.js \
  -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
  -s NO_EXIT_RUNTIME=1

# 3. Crear HTML que carga lib.js
# 4. Desde JS: Module.ccall('mi_funcion', ...)
```

`-s NO_EXIT_RUNTIME=1` evita que Emscripten termine el runtime después de `main()`, permitiendo seguir llamando funciones exportadas.
