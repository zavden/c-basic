# ccall y cwrap en Detalle

## Module.ccall()

Llamada directa a una función C exportada. Se ejecuta una vez y retorna el resultado.

### Sintaxis

```javascript
Module.ccall(
  functionName,   // string: nombre de la función C (sin prefijo _)
  returnType,     // string: 'number', 'string', 'boolean', o null
  argTypes,       // array: tipos de los argumentos ['number', 'string', ...]
  args            // array: valores de los argumentos [42, "hola", ...]
);
```

### Ejemplos

```c
// En C:
EMSCRIPTEN_KEEPALIVE
int factorial(int n) {
  int result = 1;
  for (int i = 2; i <= n; i++) result *= i;
  return result;
}

EMSCRIPTEN_KEEPALIVE
float promedio(float a, float b) {
  return (a + b) / 2.0f;
}

EMSCRIPTEN_KEEPALIVE
int longitud_string(const char *s) {
  int len = 0;
  while (s[len]) len++;
  return len;
}
```

```javascript
// En JavaScript:
const fact = Module.ccall('factorial', 'number', ['number'], [10]);
console.log(`10! = ${fact}`);  // 3628800

const avg = Module.ccall('promedio', 'number', ['number', 'number'], [3.5, 7.2]);
console.log(`Promedio = ${avg}`);  // 5.35

const len = Module.ccall('longitud_string', 'number', ['string'], ["Hola Wasm"]);
console.log(`Longitud = ${len}`);  // 9
```

## Module.cwrap()

Crea un wrapper JavaScript permanente para una función C. Útil cuando vas a llamar la misma función muchas veces.

### Sintaxis

```javascript
const jsFuncion = Module.cwrap(
  functionName,   // string: nombre de la función C
  returnType,     // string: tipo de retorno
  argTypes        // array: tipos de los argumentos
);

// Usar como función normal de JavaScript:
const resultado = jsFuncion(arg1, arg2, ...);
```

### Ejemplos

```javascript
// Crear wrappers una vez
const factorial = Module.cwrap('factorial', 'number', ['number']);
const promedio = Module.cwrap('promedio', 'number', ['number', 'number']);

// Usar muchas veces
for (let i = 0; i <= 10; i++) {
  console.log(`${i}! = ${factorial(i)}`);
}

console.log(promedio(10, 20));  // 15
console.log(promedio(3.14, 2.72));  // 2.93
```

## Pasar strings: C → JS

Cuando una función C retorna `char*`, cwrap con tipo `'string'` lo convierte automáticamente:

```c
EMSCRIPTEN_KEEPALIVE
const char* saludar(const char *nombre) {
  static char buffer[100];
  snprintf(buffer, sizeof(buffer), "Hola, %s!", nombre);
  return buffer;
}
```

```javascript
const saludar = Module.cwrap('saludar', 'string', ['string']);
console.log(saludar("WebAssembly"));  // "Hola, WebAssembly!"
```

**Importante**: el string retornado es una copia. Si C retorna un puntero a memoria dinámica, hay que tener cuidado con el ciclo de vida.

## Pasar strings: JS → C

Cuando pasas un string JavaScript a ccall/cwrap con tipo `'string'`, Emscripten automáticamente:
1. Reserva memoria en el heap de Wasm con `_malloc`.
2. Copia el string UTF-8 a esa memoria.
3. Pasa el puntero a la función C.
4. Libera la memoria después del call.

Esto funciona para llamadas simples. Para casos más complejos (buffers persistentes), hay que usar `_malloc`/`_free` manualmente.

## Esperar a que Module esté listo

Las funciones C solo están disponibles **después** de que el módulo Wasm se haya cargado:

```javascript
// Forma 1: callback onRuntimeInitialized
Module.onRuntimeInitialized = function() {
  const resultado = Module.ccall('sumar', 'number', ['number', 'number'], [3, 7]);
  console.log(resultado);
};

// Forma 2: en un <script> después del script de Emscripten
// (solo funciona si la carga es síncrona)
```

## Compilación requerida

```bash
emcc programa.c -o programa.js \
  -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
  -s NO_EXIT_RUNTIME=1
```

Sin `-s EXPORTED_RUNTIME_METHODS`, `Module.ccall` y `Module.cwrap` no existirán y obtendrás un error en tiempo de ejecución.
