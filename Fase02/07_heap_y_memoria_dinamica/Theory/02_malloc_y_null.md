# `malloc` y la Verificación de NULL

## `malloc`: reservar memoria en el heap

```c
#include <stdlib.h>

void *malloc(size_t size);
```

- **Recibe**: número de bytes a reservar.
- **Devuelve**: un puntero `void*` al inicio del bloque reservado, o `NULL` si no hay memoria suficiente.
- La memoria **no está inicializada** (contiene basura de usos anteriores).

## Uso básico

```c
// Reservar espacio para UN entero
int *ptr = malloc(sizeof(int));

// Reservar espacio para N enteros (array dinámico)
int n = 100;
int *arr = malloc(n * sizeof(int));
```

Siempre usa `sizeof(tipo)` en vez de números mágicos. `sizeof(int)` es 4 en la mayoría de sistemas, pero no está garantizado.

## El patrón obligatorio: verificar NULL

`malloc` puede fallar (memoria agotada). Devuelve `NULL` cuando falla. **Siempre** verifica antes de usar:

```c
int *ptr = malloc(sizeof(int));
if (ptr == NULL) {
    printf("Error: no se pudo reservar memoria\n");
    return 1;  // O manejar el error de otra forma
}
// Ahora es seguro usar ptr
*ptr = 42;
```

Si no verificas y `malloc` devuelve `NULL`:
```c
int *ptr = malloc(sizeof(int));
*ptr = 42;  // Si ptr es NULL → Segmentation fault
```

## ¿Cuándo falla malloc?

- Cuando el sistema se queda sin memoria (raro en un PC moderno para cantidades pequeñas).
- Cuando pides una cantidad absurda (`malloc(999999999999)`).
- En sistemas embebidos con poca RAM.

Aunque sea raro, **siempre verifica**. Es el equivalente a verificar `NULL` después de abrir un archivo.

## El cast de malloc

```c
// En C: el cast NO es necesario (void* se convierte implícitamente)
int *ptr = malloc(sizeof(int));           // OK en C

// En C++: el cast SÍ es necesario
int *ptr = (int *)malloc(sizeof(int));    // Necesario en C++
```

En este curso usamos C puro, así que no necesitas el cast. Sin embargo, verás código con cast en muchos sitios (especialmente código que debe compilar tanto en C como en C++).

## Patrón idiomático

```c
// Forma recomendada: sizeof aplicado al puntero, no al tipo
int *arr = malloc(n * sizeof(*arr));
// sizeof(*arr) = sizeof(int), pero si cambias el tipo de arr,
// sizeof(*arr) se actualiza automáticamente. Menos errores.
```

## Diagrama de flujo

```
1. Calcula cuántos bytes necesitas
2. Llama a malloc(bytes)
3. ¿Devolvió NULL?
   → SÍ: manejar error (imprimir, retornar, abortar)
   → NO: usar la memoria
4. Cuando termines: free(ptr)
5. ptr = NULL  (evitar dangling pointer)
```
