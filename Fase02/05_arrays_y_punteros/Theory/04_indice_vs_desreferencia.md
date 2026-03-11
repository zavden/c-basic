# `arr[i]` ↔ `*(arr + i)`: La Equivalencia Fundamental

## Son lo mismo

El operador de indexación `[]` es **azúcar sintáctica** (syntactic sugar) para aritmética de punteros + desreferencia:

```c
arr[i]  ≡  *(arr + i)
```

Cuando escribes `arr[3]`, el compilador lo traduce internamente a:
1. Toma la dirección base del array (`arr`).
2. Suma `3 × sizeof(tipo)` bytes.
3. Desreferencia: lee el valor en esa dirección.

Son **exactamente** la misma operación a nivel de código máquina.

## Demostración

```c
int arr[5] = {10, 20, 30, 40, 50};

// Estas líneas son idénticas:
printf("%d\n", arr[2]);        // 30 (indexación clásica)
printf("%d\n", *(arr + 2));    // 30 (aritmética + desreferencia)
printf("%d\n", 2[arr]);        // 30 (¡también funciona!)
```

La última línea es la curiosidad más rara de C: como `arr[2]` = `*(arr + 2)` = `*(2 + arr)` = `2[arr]` (la suma es conmutativa), `2[arr]` compila y funciona. **Nunca lo uses en código real**, pero es una prueba de que `[]` es solo aritmética de punteros disfrazada.

## Escribir con ambas notaciones

```c
int arr[3] = {0, 0, 0};

arr[1] = 42;        // Escribir con índice
*(arr + 2) = 99;    // Escribir con aritmética

// arr = {0, 42, 99}
```

## Con un puntero explícito

```c
int arr[5] = {10, 20, 30, 40, 50};
int *ptr = arr;

// Todas estas son equivalentes:
arr[3]          // 40
*(arr + 3)      // 40
ptr[3]          // 40  (sí, puedes usar [] con punteros)
*(ptr + 3)      // 40
```

`ptr[3]` funciona porque `[]` internamente hace `*(ptr + 3)`. No le importa si `ptr` es un array "real" o un puntero; la operación es la misma.

## ¿Cuándo usar cada notación?

| Situación | Usa | Ejemplo |
|-----------|-----|---------|
| Acceso aleatorio (ir al elemento i) | `arr[i]` | `arr[3] = 42;` |
| Recorrer secuencialmente | Puntero que avanza | `for (int *p = arr; ...)` |
| Pasar a funciones | `arr` (decae a puntero) | `funcion(arr, n);` |
| Claridad | `arr[i]` | Siempre más legible |

En la práctica, usa `arr[i]` para legibilidad. Los compiladores modernos optimizan ambas formas al mismo código máquina, así que no hay diferencia de rendimiento.

## Trampa: el `[]` no verifica límites

```c
int arr[3] = {10, 20, 30};
printf("%d\n", arr[50]);   // NO da error de compilación
                           // Lee basura de la memoria (comportamiento indefinido)
arr[-1] = 42;              // TAMPOCO da error
                           // Escribe antes del array: corrompe datos
```

`arr[50]` se traduce a `*(arr + 50)`: avanza 200 bytes desde el inicio del array y lee lo que haya ahí. C confía en que tú sabes lo que haces. Si te equivocas, no te avisa.
