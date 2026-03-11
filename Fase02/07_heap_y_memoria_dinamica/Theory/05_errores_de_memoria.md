# Errores de Memoria: El Bestiario

Los errores de memoria son los bugs más difíciles de encontrar en C porque a menudo no causan un crash inmediato, sino que corrompen datos silenciosamente y el programa falla mucho después, en un lugar completamente distinto.

## 1. Memory Leak (fuga de memoria)

Reservar memoria y nunca liberarla. Los bytes quedan "perdidos" hasta que el programa termina.

```c
void funcion() {
    int *p = malloc(1000);
    // ... usar p ...
    return;  // SIN free(p) → 1000 bytes perdidos para siempre
}
```

**Impacto**: Si la función se llama muchas veces (en un servidor, en un bucle), la memoria crece hasta que el sistema se queda sin RAM.

**Detección**: Valgrind (`valgrind --leak-check=full ./programa`).

## 2. Double Free

Liberar el mismo bloque dos veces. Corrompe las estructuras internas del gestor de memoria.

```c
int *p = malloc(sizeof(int));
free(p);
free(p);  // DOUBLE FREE: comportamiento indefinido
// Puede crashear, corromper el heap, o crear vulnerabilidades
```

**Prevención**: Pon el puntero a `NULL` después de `free`.
```c
free(p);
p = NULL;
free(p);  // Seguro: free(NULL) es un no-op
```

## 3. Use-After-Free

Usar un puntero después de haber liberado su memoria. La memoria puede haber sido reasignada a otro propósito.

```c
int *p = malloc(sizeof(int));
*p = 42;
free(p);

printf("%d\n", *p);  // USE-AFTER-FREE: p ya no es válido
// Puede imprimir 42 (por casualidad), basura, o crashear
*p = 99;             // Puede sobrescribir datos de otra reserva
```

**Prevención**: `p = NULL` después de `free`. Así `*p` causa segfault inmediato en vez de corrupción silenciosa.

## 4. Buffer Overflow en el Heap

Escribir más allá del bloque reservado, corrompiendo los metadatos del heap o datos de otros bloques.

```c
int *arr = malloc(5 * sizeof(int));
for (int i = 0; i < 10; i++) {
    arr[i] = i;  // Los índices 5-9 escriben fuera del bloque
    // Corrompe metadatos del heap o datos de otro malloc
}
```

**Impacto**: Puede causar crash en un `free()` posterior, corrupción de datos, o vulnerabilidades de seguridad.

## 5. Usar Memoria No Inicializada

`malloc` no inicializa a cero. Leer antes de escribir da basura.

```c
int *arr = malloc(5 * sizeof(int));
printf("%d\n", arr[0]);  // BASURA: valor residual de uso anterior
// Usa calloc si necesitas ceros, o inicializa manualmente
```

## 6. Free de Puntero No Dinámico

Liberar memoria que no fue reservada con malloc/calloc/realloc.

```c
int x = 42;
free(&x);           // ERROR: x está en el stack, no en el heap

int arr[10];
free(arr);          // ERROR: arr está en el stack

char *literal = "Hola";
free(literal);      // ERROR: literal está en read-only data
```

## Herramientas de detección

### Valgrind (Linux)
```bash
gcc -g -Wall programa.c -o programa
valgrind --leak-check=full --show-leak-kinds=all ./programa
```
Detecta: leaks, use-after-free, lectura no inicializada, buffer overflow.

### AddressSanitizer (GCC/Clang)
```bash
gcc -g -Wall -fsanitize=address programa.c -o programa
./programa
```
Detecta: buffer overflow, use-after-free, double free, memory leaks.

### Resumen

| Error | Causa | Síntoma | Prevención |
|-------|-------|---------|------------|
| Memory leak | No hacer `free` | Memoria crece | Siempre `free` |
| Double free | `free` dos veces | Crash o corrupción | `ptr = NULL` |
| Use-after-free | Usar tras `free` | Basura o crash | `ptr = NULL` |
| Buffer overflow | Escribir fuera | Corrupción del heap | Verificar límites |
| No inicializar | Leer sin escribir | Basura | Usar `calloc` o inicializar |
| Free no dinámico | `free` de stack | Crash | Solo `free` de malloc |
