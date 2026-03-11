# Memoria Lineal: HEAP8, HEAP32, HEAPF32

## La conexión directa con punteros

En la Fase 2 aprendiste que un puntero es una dirección de memoria. En Wasm, la memoria es un **ArrayBuffer** de JavaScript, y los punteros C son **offsets** dentro de ese buffer.

Emscripten expone este buffer como vistas tipadas:

```
Memoria lineal de Wasm (un gran ArrayBuffer)
┌────────────────────────────────────────────────┐
│ byte 0 │ byte 1 │ byte 2 │ byte 3 │ byte 4 ...│
└────────────────────────────────────────────────┘

JavaScript puede leer/escribir directamente:
  Module.HEAP8[offset]     → vista de int8   (signed byte)
  Module.HEAPU8[offset]    → vista de uint8  (unsigned byte)
  Module.HEAP16[offset/2]  → vista de int16  (short)
  Module.HEAP32[offset/4]  → vista de int32  (int)
  Module.HEAPF32[offset/4] → vista de float32 (float)
  Module.HEAPF64[offset/8] → vista de float64 (double)
```

## Las vistas de memoria

| Vista JavaScript | Tipo C equivalente | Tamaño | Divisor de offset |
|-----------------|-------------------|--------|-------------------|
| `Module.HEAP8` | `int8_t` / `char` | 1 byte | /1 |
| `Module.HEAPU8` | `uint8_t` / `unsigned char` | 1 byte | /1 |
| `Module.HEAP16` | `int16_t` / `short` | 2 bytes | /2 |
| `Module.HEAPU16` | `uint16_t` / `unsigned short` | 2 bytes | /2 |
| `Module.HEAP32` | `int32_t` / `int` | 4 bytes | /4 |
| `Module.HEAPU32` | `uint32_t` / `unsigned int` | 4 bytes | /4 |
| `Module.HEAPF32` | `float` | 4 bytes | /4 |
| `Module.HEAPF64` | `double` | 8 bytes | /8 |

## Leer datos de C desde JavaScript

```c
// En C:
EMSCRIPTEN_KEEPALIVE
int datos[4] = {10, 20, 30, 40};

EMSCRIPTEN_KEEPALIVE
int* obtener_datos() { return datos; }

EMSCRIPTEN_KEEPALIVE
int obtener_cantidad() { return 4; }
```

```javascript
// En JavaScript:
const ptr = Module._obtener_datos();   // Obtener puntero (offset)
const n = Module._obtener_cantidad();  // Obtener cantidad

// Leer los 4 enteros
for (let i = 0; i < n; i++) {
  // ptr es offset en bytes, HEAP32 indexa por 4 bytes
  const valor = Module.HEAP32[(ptr >> 2) + i];  // ptr/4 + i
  console.log(`datos[${i}] = ${valor}`);
}
// Output: 10, 20, 30, 40
```

**Nota**: `ptr >> 2` es equivalente a `ptr / 4` (shift derecho de 2 bits = dividir por 4).

## Escribir datos desde JavaScript a C

```c
// En C:
EMSCRIPTEN_KEEPALIVE
float buffer[100];

EMSCRIPTEN_KEEPALIVE
float* obtener_buffer() { return buffer; }

EMSCRIPTEN_KEEPALIVE
float sumar_buffer(int n) {
  float suma = 0;
  for (int i = 0; i < n; i++) suma += buffer[i];
  return suma;
}
```

```javascript
// En JavaScript:
const ptr = Module._obtener_buffer();

// Escribir 5 floats desde JS
const valores = [1.5, 2.5, 3.5, 4.5, 5.5];
for (let i = 0; i < valores.length; i++) {
  Module.HEAPF32[(ptr >> 2) + i] = valores[i];
}

// Llamar función C que procesa los datos
const suma = Module._sumar_buffer(valores.length);
console.log(`Suma = ${suma}`);  // 17.5
```

## Leer structs desde JavaScript

```c
// En C:
typedef struct {
  float x, y, z;
  int id;
} Punto;

EMSCRIPTEN_KEEPALIVE
Punto punto = {1.0f, 2.0f, 3.0f, 42};

EMSCRIPTEN_KEEPALIVE
Punto* obtener_punto() { return &punto; }
```

```javascript
// En JavaScript:
const ptr = Module._obtener_punto();

// Leer campos (conociendo el layout del struct)
const x = Module.HEAPF32[(ptr >> 2) + 0];     // offset +0: float x
const y = Module.HEAPF32[(ptr >> 2) + 1];     // offset +4: float y
const z = Module.HEAPF32[(ptr >> 2) + 2];     // offset +8: float z
const id = Module.HEAP32[(ptr >> 2) + 3];     // offset +12: int id

console.log(`Punto: (${x}, ${y}, ${z}) id=${id}`);
```

## Precauciones

1. **Alineación**: los offsets deben estar alineados al tamaño del tipo (4 bytes para int/float, 8 para double).
2. **Endianness**: Wasm usa little-endian, igual que x86.
3. **Memoria puede moverse**: si usas `ALLOW_MEMORY_GROWTH=1`, las vistas HEAP se recrean cuando la memoria crece. Obtener el puntero y leer inmediatamente, no guardar referencias a HEAP viejas.
4. **Padding en structs**: el layout puede incluir padding. Usar `-s ASSERTIONS=1` durante desarrollo para detectar problemas.
