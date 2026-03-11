# Operadores Relacionales y Lógicos

## Operadores relacionales (comparación)

Funcionan igual que en Python, pero devuelven `1` (verdadero) o `0` (falso), no `True`/`False`:

| Operador | Significado | Ejemplo | Resultado |
|----------|-------------|---------|-----------|
| `==` | Igual a | `5 == 5` | `1` |
| `!=` | Distinto de | `5 != 3` | `1` |
| `<` | Menor que | `3 < 5` | `1` |
| `>` | Mayor que | `3 > 5` | `0` |
| `<=` | Menor o igual | `5 <= 5` | `1` |
| `>=` | Mayor o igual | `3 >= 5` | `0` |

**Trampa clásica:** Confundir `=` (asignación) con `==` (comparación). En Python también existe, pero C no te avisa si escribes `if (x = 5)` porque eso es válido sintácticamente (asigna 5 a `x` y evalúa 5, que es "verdadero").

## ¿Qué es verdadero y qué es falso en C?

C no tiene un tipo booleano nativo como Python. En C:
- **Falso** = `0` (cero, de cualquier tipo)
- **Verdadero** = cualquier valor distinto de cero (`1`, `-3`, `42`, todos son "verdaderos")

```c
int x = 0;
if (x) {
    // NUNCA se ejecuta, porque x es 0 (falso)
}

int y = -7;
if (y) {
    // SÍ se ejecuta, porque -7 es distinto de 0 (verdadero)
}
```

Desde C99, puedes usar `#include <stdbool.h>` para tener `true`, `false` y `bool`, pero internamente siguen siendo `1`, `0` e `int`.

## Operadores lógicos

| Operador | Significado | Python equivalente |
|----------|-------------|--------------------|
| `&&` | AND lógico | `and` |
| `\|\|` | OR lógico | `or` |
| `!` | NOT lógico | `not` |

```c
int edad = 20;
int tiene_id = 1;

if (edad >= 18 && tiene_id) {
    printf("Puede entrar\n");
}
```

## Evaluación perezosa (short-circuit)

Igual que en Python, C evalúa de izquierda a derecha y **se detiene** en cuanto sabe el resultado:

- `&&`: Si el lado izquierdo es falso, **no evalúa** el lado derecho (ya sabe que el resultado es falso).
- `||`: Si el lado izquierdo es verdadero, **no evalúa** el lado derecho (ya sabe que el resultado es verdadero).

```c
// Si ptr es NULL (0), C NO evalúa *ptr (que causaría un crash)
if (ptr != NULL && *ptr > 10) {
    // Seguro: solo llega aquí si ptr no es NULL
}
```

Esto es idéntico a escribir `if ptr is not None and ptr.value > 10` en Python. La evaluación perezosa protege contra errores.
