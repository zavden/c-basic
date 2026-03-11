# `calloc` y `realloc`: Variantes de Reserva

## `calloc`: reservar e inicializar a cero

```c
#include <stdlib.h>

void *calloc(size_t n_elementos, size_t tamano_elemento);
```

- Reserva espacio para `n_elementos`, cada uno de `tamano_elemento` bytes.
- **Inicializa toda la memoria a cero** (a diferencia de `malloc`).
- Devuelve `NULL` si falla.

```c
// Equivalente a malloc + memset:
int *arr = calloc(10, sizeof(int));
// arr contiene {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}

// Con malloc tendrías:
int *arr2 = malloc(10 * sizeof(int));
// arr2 contiene BASURA (valores de uso anterior de esa memoria)
memset(arr2, 0, 10 * sizeof(int));  // Ahora sí tiene ceros
```

### ¿Cuándo usar calloc vs malloc?

| Situación | Usa |
|-----------|-----|
| Necesitas la memoria a cero | `calloc` |
| Vas a llenar toda la memoria inmediatamente | `malloc` (más rápido) |
| Arrays de contadores, flags, tablas | `calloc` |
| Buffers que llenarás con datos leídos | `malloc` |

## `realloc`: redimensionar un bloque existente

```c
#include <stdlib.h>

void *realloc(void *ptr, size_t nuevo_tamano);
```

- Cambia el tamaño de un bloque previamente reservado con `malloc`/`calloc`.
- **Preserva** el contenido existente (hasta el mínimo entre el tamaño viejo y el nuevo).
- Si el nuevo tamaño es mayor, los bytes extra **no están inicializados**.
- Puede devolver un puntero **diferente** (si necesitó mover el bloque a otra ubicación).
- Devuelve `NULL` si falla (**sin liberar** el bloque original).

```c
int *arr = malloc(5 * sizeof(int));
// arr tiene espacio para 5 ints

arr[0] = 10; arr[1] = 20; arr[2] = 30; arr[3] = 40; arr[4] = 50;

// Necesitamos más espacio: 10 ints
int *temp = realloc(arr, 10 * sizeof(int));
if (temp == NULL) {
    // Error: arr sigue siendo válido con los 5 ints originales
    printf("Error al redimensionar\n");
} else {
    arr = temp;  // Si tuvo éxito, usar el nuevo puntero
    // arr[0..4] mantienen sus valores (10, 20, 30, 40, 50)
    // arr[5..9] contienen basura
}
```

### La trampa de realloc

**Nunca** hagas esto:
```c
arr = realloc(arr, nuevo_tamano);
// Si realloc falla, arr = NULL
// Perdiste el puntero original → memory leak del bloque viejo
```

**Siempre** usa una variable temporal:
```c
int *temp = realloc(arr, nuevo_tamano);
if (temp != NULL) {
    arr = temp;
}
```

## Casos especiales

```c
// realloc(NULL, n) equivale a malloc(n)
int *p = realloc(NULL, 100);  // = malloc(100)

// realloc(ptr, 0) equivale a free(ptr) en algunas implementaciones
// Pero el comportamiento es "implementation-defined" en C11.
// NO lo uses como free. Usa free() explícitamente.
```

## Patrón: array que crece dinámicamente

```c
int capacidad = 4;
int tamano = 0;
int *datos = malloc(capacidad * sizeof(int));

// Añadir elemento: si no cabe, duplicar capacidad
if (tamano >= capacidad) {
    capacidad *= 2;
    int *temp = realloc(datos, capacidad * sizeof(int));
    if (temp == NULL) {
        // Manejar error
    }
    datos = temp;
}
datos[tamano++] = nuevo_valor;
```

Este patrón es exactamente lo que hace `list.append()` en Python internamente. La diferencia es que en Python es automático y en C lo haces tú.
