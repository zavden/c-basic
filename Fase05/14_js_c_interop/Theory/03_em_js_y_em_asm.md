# EM_JS y EM_ASM: JavaScript desde C

## El problema inverso

En el tema anterior, JavaScript llama a C. Ahora vemos el caso inverso: **C llama a JavaScript**.

¿Por qué? Porque desde C (Wasm) no puedes:
- Manipular el DOM
- Hacer `fetch` a una API
- Mostrar un `alert`
- Escribir en un `<canvas>`

Necesitas "escapar" a JavaScript para interactuar con el navegador.

## EM_ASM: JavaScript inline en C

Ejecuta JavaScript directamente desde código C. Es como `asm()` pero para JavaScript:

```c
#include <emscripten.h>

int main() {
  // JavaScript inline sin parámetros
  EM_ASM(
    alert('Hola desde C via EM_ASM!');
  );

  // Con valor de retorno (EM_ASM_INT, EM_ASM_DOUBLE)
  int ancho = EM_ASM_INT(
    return window.innerWidth;
  );
  printf("Ancho de ventana: %d px\n", ancho);

  // Con parámetros ($0, $1, $2...)
  int a = 10, b = 20;
  int suma = EM_ASM_INT({
    console.log('Sumando', $0, '+', $1);
    return $0 + $1;
  }, a, b);
  printf("Suma desde JS: %d\n", suma);

  return 0;
}
```

### Variantes de EM_ASM

| Macro | Retorno | Uso |
|-------|---------|-----|
| `EM_ASM(...)` | `void` | Ejecutar JS sin retorno |
| `EM_ASM_INT({...}, args)` | `int` | Retornar un entero |
| `EM_ASM_DOUBLE({...}, args)` | `double` | Retornar un double |

### Parámetros

Los parámetros C se pasan como `$0`, `$1`, `$2`... dentro del bloque JS:

```c
float x = 3.14f;
char *msg = "Hola";

EM_ASM({
  console.log('Valor:', $0);           // $0 = x (como número)
  // NOTA: $1 sería un puntero, no un string
  // Para strings, usar UTF8ToString($1)
  console.log('Mensaje:', UTF8ToString($1));
}, x, msg);
```

## EM_JS: función JavaScript declarada en C

Define una función JavaScript completa que se puede llamar como una función C normal:

```c
#include <emscripten.h>

// Declarar una función JavaScript
EM_JS(void, mostrar_alerta, (const char *msg), {
  alert(UTF8ToString(msg));
});

EM_JS(int, obtener_hora, (), {
  return new Date().getHours();
});

EM_JS(double, js_random, (), {
  return Math.random();
});

EM_JS(void, escribir_dom, (const char *id, const char *texto), {
  var el = document.getElementById(UTF8ToString(id));
  if (el) el.textContent = UTF8ToString(texto);
});

int main() {
  mostrar_alerta("Hola desde EM_JS!");

  int hora = obtener_hora();
  printf("Son las %d:00\n", hora);

  double r = js_random();
  printf("Random: %.6f\n", r);

  escribir_dom("output", "Texto desde C!");

  return 0;
}
```

### Sintaxis de EM_JS

```c
EM_JS(tipo_retorno, nombre_funcion, (parametros_c), {
  // Código JavaScript
  // Usar UTF8ToString(ptr) para convertir char* a string JS
  // return valor; si tipo_retorno no es void
});
```

## EM_ASM vs EM_JS

| Aspecto | `EM_ASM` | `EM_JS` |
|---------|----------|---------|
| Dónde | Inline dentro de funciones C | Declaración global |
| Reutilizable | No (código inline) | Sí (función con nombre) |
| Parámetros | `$0`, `$1`... | Nombres de C normales |
| Legibilidad | Rápido para código corto | Mejor para código largo |
| Debug | Más difícil | Más fácil |

## UTF8ToString y stringToUTF8

Cuando pasas `char*` de C a JS:
- El valor que llega a JS es un **número** (el puntero = offset en memoria lineal).
- Usar `UTF8ToString(ptr)` para convertirlo a string JavaScript.

Cuando quieres pasar un string de JS a C:
```javascript
// En EM_JS:
var len = lengthBytesUTF8(str) + 1;
var ptr = _malloc(len);
stringToUTF8(str, ptr, len);
// ptr es ahora un puntero C válido
// No olvidar _free(ptr) cuando ya no se necesite
```

## Compilación

No necesitas flags especiales para EM_ASM o EM_JS:

```bash
emcc programa.c -o programa.html
```

El compilador procesa las macros automáticamente.
