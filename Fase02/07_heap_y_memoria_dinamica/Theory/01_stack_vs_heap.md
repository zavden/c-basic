# Stack vs Heap: Dos Mundos de Memoria

## La memoria de un programa en C

Cuando ejecutas un programa en C, el sistema operativo le asigna varias zonas de memoria:

```
Dirección alta
┌──────────────────┐
│     Stack        │  ← Variables locales, parámetros, direcciones de retorno
│  (crece hacia    │    Gestionada AUTOMÁTICAMENTE
│   abajo)         │
├──────────────────┤
│                  │
│  (espacio libre) │
│                  │
├──────────────────┤
│     Heap         │  ← Memoria dinámica (malloc/free)
│  (crece hacia    │    Gestionada MANUALMENTE por ti
│   arriba)        │
├──────────────────┤
│   Data / BSS     │  ← Variables globales y estáticas
├──────────────────┤
│     Text         │  ← Código del programa (instrucciones)
Dirección baja
```

## Stack (pila)

La memoria que hemos usado hasta ahora. Cada vez que llamas a una función, se crea un **frame** en el stack con sus variables locales. Cuando la función retorna, el frame se destruye automáticamente.

```c
void funcion() {
    int x = 42;         // x vive en el stack
    char buf[100];      // buf vive en el stack
    // Al retornar, x y buf se destruyen automáticamente
}
```

| Característica | Stack |
|---------------|-------|
| Gestión | **Automática** (el compilador) |
| Velocidad | Muy rápida (solo mover un puntero) |
| Tamaño | **Limitado** (~1-8 MB en Linux) |
| Duración | Hasta que la función retorna |
| Fragmentación | No |

## Heap (montón)

Memoria que **tú** reservas explícitamente con `malloc()` y **tú** liberas con `free()`. Vive hasta que la liberes, sin importar qué función la creó.

```c
void funcion() {
    int *p = malloc(sizeof(int));  // Reserva en el heap
    *p = 42;
    // Al retornar, p (el puntero) se destruye del stack,
    // pero los 4 bytes del heap SIGUEN RESERVADOS.
    // Si no haces free(p) antes de retornar → memory leak
}
```

| Característica | Heap |
|---------------|------|
| Gestión | **Manual** (malloc/free) |
| Velocidad | Más lenta (buscar espacio libre) |
| Tamaño | **Grande** (GBs, limitado por RAM + swap) |
| Duración | Hasta que llames `free()` |
| Fragmentación | Sí (puede ocurrir) |

## ¿Cuándo usar cada una?

| Situación | Usa |
|-----------|-----|
| Variables locales simples (`int x`, `char buf[50]`) | Stack |
| Tamaño conocido en compilación y pequeño | Stack |
| Tamaño determinado en ejecución (por el usuario) | **Heap** |
| Datos que deben sobrevivir a la función que los creó | **Heap** |
| Arrays muy grandes (> unos KB) | **Heap** |
| Estructuras de datos dinámicas (listas, árboles) | **Heap** |

## Comparación con Python

En Python, **todo** vive en el heap. Cuando haces `x = 42`, Python reserva memoria en el heap para un objeto `int` y el garbage collector la libera cuando nadie la usa. En C, tú decides dónde vive cada dato y eres responsable de liberarlo.

## Stack overflow

Si usas demasiado stack (recursión infinita o arrays locales enormes), obtienes un **stack overflow** (desbordamiento de pila):

```c
void infinita() {
    int arr[10000];     // 40 KB por cada llamada
    infinita();         // Recursión infinita → stack overflow
}
```

El programa crashea con `Segmentation fault`. La solución: usa el heap para datos grandes.
