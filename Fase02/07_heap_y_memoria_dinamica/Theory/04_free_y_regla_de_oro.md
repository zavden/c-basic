# `free` y la Regla de Oro

## `free`: devolver memoria al sistema

```c
#include <stdlib.h>

void free(void *ptr);
```

- Libera un bloque previamente reservado con `malloc`, `calloc` o `realloc`.
- Después de `free`, el puntero queda **inválido** (dangling pointer). Usarlo es comportamiento indefinido.
- `free(NULL)` es seguro (no hace nada). Es un no-op por diseño.

## La regla de oro

> **Cada `malloc` necesita exactamente un `free`.**

- Cero `free` → **memory leak** (la memoria nunca se devuelve).
- Dos `free` → **double free** (corrompe el gestor de memoria → crash o vulnerabilidad).
- `free` de algo no reservado con malloc → **comportamiento indefinido**.

```c
// CORRECTO: un malloc, un free
int *p = malloc(sizeof(int));
*p = 42;
free(p);

// INCORRECTO: olvidar free (memory leak)
int *q = malloc(100);
// ... se pierde q sin hacer free → esos 100 bytes nunca se recuperan

// INCORRECTO: doble free
int *r = malloc(sizeof(int));
free(r);
free(r);  // CRASH o corrupción del heap
```

## Patrón seguro: free + NULL

Después de `free`, pon el puntero a `NULL` para evitar uso accidental:

```c
int *ptr = malloc(sizeof(int));
// ... usar ptr ...
free(ptr);
ptr = NULL;  // Ahora si accidentalmente usas ptr, obtendrás segfault
             // en vez de corrupción silenciosa

// Si vuelves a hacer free, es seguro:
free(ptr);   // free(NULL) no hace nada
```

## ¿Quién libera qué?

En código profesional, debes tener claro **quién es responsable** de liberar cada bloque. Estrategias comunes:

### 1. El que reserva, libera (ownership simple)
```c
void procesar() {
    int *datos = malloc(100 * sizeof(int));
    // ... usar datos ...
    free(datos);  // La misma función que reservó, libera
}
```

### 2. El llamante es dueño
```c
// La función crea y DEVUELVE la memoria. El llamante debe liberar.
int *crear_datos(int n) {
    int *datos = malloc(n * sizeof(int));
    // ... llenar datos ...
    return datos;  // El llamante debe hacer free()
}

int main() {
    int *d = crear_datos(10);
    // ... usar d ...
    free(d);  // Responsabilidad del llamante
}
```

### 3. Función de destrucción (API pattern)
```c
// Patrón de APIs profesionales: crear/destruir
int *crear_buffer(int n);
void destruir_buffer(int *buf);
```

## Comparación con Python

| Aspecto | Python | C |
|---------|--------|---|
| Reservar | `x = [0] * 100` (automático) | `malloc(100 * sizeof(int))` |
| Liberar | Garbage Collector (automático) | `free(ptr)` (manual) |
| Memory leaks | Casi imposible | **Muy fácil** olvidarse |
| Double free | Imposible | Crash o corrupción |

En Python, el garbage collector hace `free` por ti. En C, **tú eres el garbage collector**.

## Reglas para no fallar

1. **Siempre** verifica que `malloc` no devolvió `NULL`.
2. **Siempre** haz `free` cuando termines con la memoria.
3. **Siempre** pon el puntero a `NULL` después de `free`.
4. **Nunca** hagas `free` de algo que no vino de `malloc`/`calloc`/`realloc`.
5. **Nunca** hagas `free` dos veces del mismo bloque.
6. **Nunca** uses un puntero después de `free`.
