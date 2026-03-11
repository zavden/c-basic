# Arrays en Memoria: Bloques Contiguos

## ¿Qué es un array en C?

Un array es una secuencia de elementos **del mismo tipo** almacenados en posiciones **contiguas** (una al lado de la otra) en la RAM. Es el concepto más importante para entender cómo funcionan los buffers de GPU, la memoria lineal de WebAssembly y cualquier estructura de datos en C.

```c
int numeros[5] = {10, 20, 30, 40, 50};
```

En memoria, se ve así:

```
Dirección:  0x1000   0x1004   0x1008   0x100C   0x1010
           ┌────────┬────────┬────────┬────────┬────────┐
           │   10   │   20   │   30   │   40   │   50   │
           └────────┴────────┴────────┴────────┴────────┘
Índice:     [0]      [1]      [2]      [3]      [4]
```

Cada elemento ocupa `sizeof(int)` = 4 bytes. Están pegados: no hay huecos entre ellos.

## Comparación con Python

| Aspecto | Python (`list`) | C (array) |
|---------|----------------|-----------|
| Tipos | Puede mezclar (`[1, "hola", 3.14]`) | Todos del **mismo tipo** |
| Tamaño | Dinámico (crece y decrece) | **Fijo** al declararlo |
| Memoria | Dispersa (cada elemento es un objeto separado) | **Contigua** (un bloque sólido) |
| Acceso | `lista[i]` | `arr[i]` (idéntico) |
| Bounds check | `IndexError` si te pasas | **Silencio**: lee/escribe basura o crashea |

La última diferencia es **crítica**: en Python, `lista[100]` cuando la lista tiene 5 elementos lanza una excepción. En C, `arr[100]` cuando el array tiene 5 elementos **compila sin error**, se ejecuta sin aviso, y lee basura de la memoria (o peor, corrompe datos). C **no verifica límites**.

## Declaración e inicialización

```c
// Tamaño explícito
int a[5];                          // 5 enteros sin inicializar (contienen basura)
int b[5] = {1, 2, 3, 4, 5};       // 5 enteros inicializados
int c[5] = {1, 2};                 // {1, 2, 0, 0, 0} — el resto se llena con 0
int d[5] = {0};                    // {0, 0, 0, 0, 0} — todos ceros

// Tamaño implícito (el compilador cuenta los elementos)
int e[] = {10, 20, 30};           // 3 enteros (el compilador deduce el tamaño)

// Calcular el número de elementos
int tamano = sizeof(e) / sizeof(e[0]);  // 12 / 4 = 3
```

## Acceso por índice

Los índices empiezan en `0` (igual que en Python):

```c
int arr[3] = {100, 200, 300};
printf("%d\n", arr[0]);   // 100 (primer elemento)
printf("%d\n", arr[2]);   // 300 (último elemento)
// arr[3] -> FUERA DE LÍMITES: comportamiento indefinido
```

## ¿Por qué contiguos?

La contigüidad es la razón por la que los arrays son **rápidos**. La CPU carga bloques de memoria a su caché; si los datos están juntos, todo cabe en caché y el acceso es extremadamente rápido. Si estuvieran dispersos (como en Python), cada acceso podría requerir ir a una zona distinta de la RAM.

Esto es exactamente lo que hace la GPU: trabaja con buffers de datos contiguos. Cuando envías un array de vértices a WebGPU, envías un bloque contiguo de floats. No hay listas enlazadas ni objetos dispersos en la GPU.
