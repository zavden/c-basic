# _malloc y _free desde JavaScript

## El problema

¿Cómo pasar un **array grande** de JavaScript a una función C que espera un puntero?

```c
// C espera un puntero a un buffer de floats
EMSCRIPTEN_KEEPALIVE
float procesar(float *datos, int n) {
  float suma = 0;
  for (int i = 0; i < n; i++) suma += datos[i];
  return suma / n;
}
```

No puedes pasar un `Float32Array` de JavaScript directamente. Necesitas:
1. Reservar memoria en el heap de Wasm (`_malloc`)
2. Copiar los datos al heap
3. Llamar la función C con el puntero
4. Leer el resultado
5. Liberar la memoria (`_free`)

## El patrón completo

```javascript
// 1. Datos en JavaScript
const datos = new Float32Array([1.5, 2.5, 3.5, 4.5, 5.5]);

// 2. Reservar memoria en el heap de Wasm
const nBytes = datos.length * datos.BYTES_PER_ELEMENT; // 5 * 4 = 20 bytes
const ptr = Module._malloc(nBytes);

// 3. Copiar datos al heap
Module.HEAPF32.set(datos, ptr >> 2);  // ptr/4 porque HEAPF32 indexa por 4 bytes

// 4. Llamar función C
const promedio = Module._procesar(ptr, datos.length);
console.log(`Promedio = ${promedio}`);  // 3.5

// 5. Liberar memoria
Module._free(ptr);
```

## Desglose paso a paso

### Paso 2: `_malloc`

```javascript
const ptr = Module._malloc(numBytes);
```

- Reserva `numBytes` bytes en el heap de Wasm.
- Retorna un **puntero** (offset entero en la memoria lineal).
- Si falla, retorna 0 (NULL).

### Paso 3: Copiar datos

```javascript
// Para Float32Array:
Module.HEAPF32.set(datos, ptr >> 2);

// Para Int32Array:
Module.HEAP32.set(datosInt, ptr >> 2);

// Para Uint8Array (bytes):
Module.HEAPU8.set(datosBytes, ptr);

// Copiar byte a byte (genérico):
for (let i = 0; i < datos.length; i++) {
  Module.HEAPF32[(ptr >> 2) + i] = datos[i];
}
```

### Paso 5: `_free`

```javascript
Module._free(ptr);
```

- Libera la memoria reservada con `_malloc`.
- Igual que `free()` en C: **no usar el puntero después**.

## Pasar strings manualmente

Para strings más complejos que lo que `ccall('string')` maneja:

```javascript
// JS → C
function stringToPtr(str) {
  const len = Module.lengthBytesUTF8(str) + 1;  // +1 para null terminator
  const ptr = Module._malloc(len);
  Module.stringToUTF8(str, ptr, len);
  return ptr;
}

// Usar:
const ptr = stringToPtr("Hola desde JavaScript");
Module._mi_funcion_c(ptr);
Module._free(ptr);

// C → JS
function ptrToString(ptr) {
  return Module.UTF8ToString(ptr);
}
```

## Pasar resultados de C a JavaScript

Cuando C retorna un buffer de resultados:

```c
EMSCRIPTEN_KEEPALIVE
float* transformar(float *entrada, int n) {
  float *salida = malloc(n * sizeof(float));
  for (int i = 0; i < n; i++) {
    salida[i] = entrada[i] * 2.0f + 1.0f;
  }
  return salida;  // JavaScript debe liberar con _free
}
```

```javascript
// Enviar datos
const entrada = new Float32Array([1, 2, 3, 4, 5]);
const ptrIn = Module._malloc(entrada.length * 4);
Module.HEAPF32.set(entrada, ptrIn >> 2);

// Llamar C
const ptrOut = Module._transformar(ptrIn, entrada.length);

// Leer resultados
const salida = new Float32Array(entrada.length);
for (let i = 0; i < entrada.length; i++) {
  salida[i] = Module.HEAPF32[(ptrOut >> 2) + i];
}
console.log(salida);  // [3, 5, 7, 9, 11]

// Liberar AMBOS buffers
Module._free(ptrIn);
Module._free(ptrOut);
```

## Errores comunes

1. **Olvidar `_free`**: memory leak en el heap de Wasm.
2. **Usar offset incorrecto**: `HEAP32[ptr]` vs `HEAP32[ptr >> 2]`.
3. **Escribir fuera del buffer**: Wasm no tiene protección de bounds.
4. **Usar puntero después de `_free`**: use-after-free, igual que en C nativo.
5. **No esperar a Module ready**: `_malloc` no existe hasta que el módulo se cargó.

## Compilación

```bash
emcc programa.c -o programa.js \
  -s EXPORTED_FUNCTIONS="['_main','_malloc','_free','_procesar']" \
  -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']"
```

`_malloc` y `_free` deben estar en `EXPORTED_FUNCTIONS` si los vas a usar desde JS.
