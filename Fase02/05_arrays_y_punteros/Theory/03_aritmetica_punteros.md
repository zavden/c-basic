# Aritmética de Punteros

## El concepto clave

Cuando sumas un entero a un puntero, el puntero **no avanza ese número de bytes**. Avanza ese número de **elementos** (es decir, `n × sizeof(tipo)` bytes).

```c
int arr[5] = {10, 20, 30, 40, 50};
int *ptr = arr;  // ptr apunta a arr[0]

// ptr + 1 → avanza sizeof(int) = 4 bytes → apunta a arr[1]
// ptr + 2 → avanza 2 × 4 = 8 bytes → apunta a arr[2]
// ptr + n → avanza n × sizeof(int) bytes → apunta a arr[n]
```

Visualmente:

```
Memoria:     [10]  [20]  [30]  [40]  [50]
Dirección:   1000  1004  1008  100C  1010
             ↑     ↑     ↑     ↑     ↑
             ptr   ptr+1 ptr+2 ptr+3 ptr+4
```

El compilador hace la multiplicación por ti. Si `ptr` fuera `char*`, `ptr + 1` avanzaría solo 1 byte. Si fuera `double*`, avanzaría 8 bytes. **El tipo del puntero determina el tamaño del paso.**

## Operaciones válidas

| Operación | Resultado | Ejemplo |
|-----------|-----------|---------|
| `ptr + n` | Puntero que apunta `n` elementos adelante | `*(ptr + 2)` = tercer elemento |
| `ptr - n` | Puntero que apunta `n` elementos atrás | `*(ptr - 1)` = elemento anterior |
| `ptr++` | Avanza ptr al siguiente elemento | `ptr` apunta al siguiente |
| `ptr--` | Retrocede ptr al elemento anterior | `ptr` apunta al anterior |
| `ptr2 - ptr1` | Número de elementos **entre** dos punteros | `&arr[4] - &arr[1]` = 3 |
| `ptr1 < ptr2` | Comparación: ¿ptr1 está antes que ptr2? | Útil para recorrer |

## Operaciones inválidas

| Operación | Por qué falla |
|-----------|---------------|
| `ptr1 + ptr2` | No tiene sentido sumar dos direcciones |
| `ptr * 2` | No puedes multiplicar una dirección |
| `ptr / 2` | No puedes dividir una dirección |

Solo puedes sumar/restar **enteros** a punteros, y restar **punteros del mismo tipo** entre sí.

## Recorrer un array con aritmética de punteros

```c
int arr[5] = {10, 20, 30, 40, 50};

// Método 1: índice (familiar, como Python)
for (int i = 0; i < 5; i++) {
    printf("%d ", arr[i]);
}

// Método 2: puntero + desplazamiento
for (int i = 0; i < 5; i++) {
    printf("%d ", *(arr + i));
}

// Método 3: puntero que avanza (idiomático en C)
for (int *ptr = arr; ptr < arr + 5; ptr++) {
    printf("%d ", *ptr);
}
```

Los tres hacen lo mismo. El método 3 es el más eficiente (en teoría) porque el puntero ya está en la posición correcta y no necesita recalcular `arr + i` cada vez.

## Resta de punteros: distancia en elementos

```c
int arr[10];
int *inicio = &arr[2];
int *fin    = &arr[7];

ptrdiff_t distancia = fin - inicio;  // 5 (elementos, no bytes)
// ptrdiff_t es el tipo correcto para el resultado de restar punteros
```

Solo puedes restar punteros que apunten **al mismo array** (o a uno más allá del final). Restar punteros a arrays distintos es comportamiento indefinido.

## Conexión con WebGPU

Cuando creas un buffer de vértices para la GPU, es un array contiguo de floats. La GPU accede a los datos avanzando por el buffer con strides (pasos) de tamaño fijo, exactamente como la aritmética de punteros. Entender `ptr + n` aquí es entender cómo la GPU lee datos de los buffers.
