# Array Decay: El Nombre del Array ES un Puntero

## La regla fundamental

En casi todos los contextos, el nombre de un array **decae** (se convierte automáticamente) en un puntero a su primer elemento:

```c
int arr[5] = {10, 20, 30, 40, 50};

// Estas dos expresiones son equivalentes:
int *ptr1 = arr;        // arr decae a &arr[0]
int *ptr2 = &arr[0];    // Explícitamente: dirección del primer elemento

// ptr1 == ptr2  → verdadero
```

Esto significa que cuando escribes `arr` sin corchetes, C lo interpreta como "la dirección del primer elemento". **No** te da una copia del array ni el array entero; te da un puntero.

## Las 3 excepciones (donde NO decae)

El array conserva su identidad completa solo en estos casos:

1. **`sizeof(arr)`**: Devuelve el tamaño total del array (no del puntero).
   ```c
   int arr[5];
   sizeof(arr);     // 20 (5 × 4 bytes)
   sizeof(&arr[0]); // 8 (tamaño de un puntero en 64-bit)
   ```

2. **`&arr`**: Da la dirección del array completo (tipo `int (*)[5]`), no solo del primer elemento.

3. **Inicialización con string literal**: `char str[] = "hola"` copia el literal al array.

En **cualquier otro contexto** (pasar a funciones, asignar a un puntero, usarlo en expresiones), el array decae a puntero.

## Consecuencia mortal: arrays en funciones

Cuando pasas un array a una función, **no** se copia el array. Se pasa un puntero al primer elemento:

```c
void funcion(int arr[]) {
    // arr aquí es int*, NO un array real
    sizeof(arr);  // 8 (tamaño del puntero), NO 20
}

int main() {
    int datos[5] = {1, 2, 3, 4, 5};
    sizeof(datos);  // 20 (tamaño real del array)
    funcion(datos); // Se pasa &datos[0], no una copia
}
```

**Estas tres declaraciones de parámetro son idénticas** para el compilador:
```c
void f(int arr[]);      // Parece un array, pero es un puntero
void f(int arr[5]);     // El 5 se ignora (decorativo)
void f(int *arr);       // La verdad: es un puntero
```

Por eso siempre debes pasar el tamaño como parámetro extra:
```c
void f(int *arr, int tamano);
```

## ¿Por qué C hace esto?

Eficiencia. Copiar un array de 10,000 enteros cada vez que lo pasas a una función sería lentísimo. Pasando solo un puntero (8 bytes), la función puede acceder al array original directamente. Es el mismo principio que usa WebGPU: pasas un puntero al buffer de datos, no copias los datos.

## Diagrama mental

```
int arr[5] = {10, 20, 30, 40, 50};

En main:
  arr ──→ es un array real (sizeof = 20)
  arr  ≈  &arr[0] (decae a puntero en la mayoría de contextos)

En una función que recibe arr:
  arr ──→ es SOLO un puntero (sizeof = 8)
  arr  =  &arr[0] (el array original vive en main, aquí solo tienes la dirección)
```
