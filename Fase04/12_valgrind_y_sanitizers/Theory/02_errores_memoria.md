# Tipos de Errores de Memoria

## 1. Memory Leak (fuga de memoria)

Reservar memoria con `malloc` y nunca llamar `free`:

```c
void funcion() {
    int *p = malloc(100 * sizeof(int));
    // ... usar p ...
    // ¡Falta free(p)!
}  // p sale de scope, la memoria queda reservada para siempre
```

Valgrind reporta:
```
definitely lost: 400 bytes in 1 blocks
```

**Impacto**: el programa consume cada vez más memoria. En un servidor o render loop, eventualmente consume toda la RAM.

## 2. Invalid Read / Invalid Write

Acceder a memoria fuera de los límites de lo reservado:

```c
int *arr = malloc(5 * sizeof(int));
arr[5] = 99;    // Invalid write: arr[5] no existe (0-4 son válidos)
int x = arr[10]; // Invalid read: fuera de límites
free(arr);
```

Valgrind reporta:
```
Invalid write of size 4
   at 0x...: main (programa.c:3)
 Address 0x... is 0 bytes after a block of size 20 alloc'd
```

**Impacto**: corrupción de datos, crashes intermitentes, vulnerabilidades de seguridad.

## 3. Use of Uninitialized Value

Usar una variable sin haberle asignado un valor:

```c
int x;           // No inicializada → contiene basura
if (x > 0) {     // Usar basura en una condición
    printf("positivo\n");
}

int *arr = malloc(10 * sizeof(int));
printf("%d\n", arr[0]);  // malloc no inicializa a 0
```

Valgrind reporta:
```
Conditional jump or move depends on uninitialised value(s)
   at 0x...: main (programa.c:3)
```

**Impacto**: comportamiento impredecible, funciona en tu máquina pero falla en otra.

## 4. Double Free

Llamar `free` dos veces sobre la misma dirección:

```c
int *p = malloc(sizeof(int));
free(p);
free(p);  // Double free → crash o corrupción del heap
```

Valgrind reporta:
```
Invalid free() / delete / delete[] / realloc()
   at 0x...: free (vg_replace_malloc.c:...)
   by 0x...: main (programa.c:4)
 Address 0x... is 0 bytes inside a block of size 4 free'd
```

**Prevención**: asignar `NULL` después de `free`:
```c
free(p);
p = NULL;  // Si se hace free(NULL), no pasa nada
```

## 5. Use After Free

Acceder a memoria ya liberada:

```c
int *p = malloc(sizeof(int));
*p = 42;
free(p);
printf("%d\n", *p);  // Use after free: p apunta a memoria liberada
```

**Impacto**: la memoria puede haber sido reasignada a otro `malloc`. Puedes leer datos de otra parte del programa o crashear.

## 6. Invalid Free

Llamar `free` sobre una dirección que no vino de `malloc`:

```c
int x = 5;
free(&x);      // x está en el stack, no en el heap

int *arr = malloc(10 * sizeof(int));
free(arr + 3); // Dirección inválida (no es el inicio del bloque)
```

## Resumen visual

```
malloc(N) ──────────────── free(p) ──────────── programa termina
    │                         │                       │
    ├─ p[0..N-1]: válido     │                       │
    ├─ p[N]: INVALID WRITE   │                       │
    ├─ p[-1]: INVALID WRITE  │                       │
    │                         ├─ *p: USE AFTER FREE   │
    │                         ├─ free(p): DOUBLE FREE │
    │                         │                       ├─ sin free: LEAK
```
