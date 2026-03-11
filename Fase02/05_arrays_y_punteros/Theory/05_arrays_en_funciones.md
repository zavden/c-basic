# Pasar Arrays a Funciones

## El problema: sizeof se pierde

Cuando pasas un array a una función, el array decae a puntero. Esto tiene una consecuencia directa: **pierdes la información del tamaño**.

```c
void imprimir(int arr[]) {
    // arr aquí es int*, NO un array
    int n = sizeof(arr) / sizeof(arr[0]);
    // ¡MAL! sizeof(arr) = 8 (tamaño del puntero)
    // n = 8/4 = 2 (resultado incorrecto)
}

int main() {
    int datos[100] = {0};
    int n = sizeof(datos) / sizeof(datos[0]);
    // CORRECTO: sizeof(datos) = 400, n = 100

    imprimir(datos);  // Pasa un puntero, no 400 bytes
}
```

## La solución: siempre pasar el tamaño

```c
void imprimir(int *arr, int tamano) {
    for (int i = 0; i < tamano; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int datos[] = {10, 20, 30, 40, 50};
    int n = sizeof(datos) / sizeof(datos[0]);
    imprimir(datos, n);
}
```

Este patrón de `(puntero, tamaño)` es **universal** en C. Lo verás en:
- La librería estándar (`memcpy`, `memset`, `fread`, `fwrite`).
- APIs de WebGPU (`wgpuQueueWriteBuffer(queue, buffer, offset, data, size)`).
- Cualquier función que trabaje con arrays.

## La función puede modificar el array original

Como la función recibe un puntero al array original (no una copia), cualquier modificación dentro de la función afecta al array en `main`:

```c
void duplicar_elementos(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] *= 2;  // Modifica el array original
    }
}

int main() {
    int datos[] = {1, 2, 3};
    duplicar_elementos(datos, 3);
    // datos ahora es {2, 4, 6}
}
```

Esto es intencional y útil, pero si quieres que la función **no** modifique el array, usa `const`:

```c
void solo_leer(const int *arr, int n) {
    // arr[i] = 99;  // ERROR DE COMPILACIÓN: arr es const
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);  // Solo lectura: OK
    }
}
```

El `const` es una promesa al compilador: "esta función no va a modificar el array". Si intentas escribir, GCC te dará un error.

## Devolver un array desde una función

En C, **no puedes devolver un array directamente** de una función. Tienes tres opciones:

### Opción 1: El llamante pasa el buffer de destino
```c
void generar_cuadrados(int *resultado, int n) {
    for (int i = 0; i < n; i++) {
        resultado[i] = (i + 1) * (i + 1);
    }
}

int main() {
    int cuadrados[5];
    generar_cuadrados(cuadrados, 5);
    // cuadrados = {1, 4, 9, 16, 25}
}
```

### Opción 2: Usar memoria dinámica (módulo 07)
```c
int* generar_cuadrados(int n) {
    int *resultado = malloc(n * sizeof(int));
    // ... llenar ...
    return resultado;  // El llamante debe hacer free()
}
```

### Opción 3 (INCORRECTA): Devolver un array local
```c
int* mala_idea(void) {
    int local[5] = {1, 2, 3, 4, 5};
    return local;  // PELIGRO: local se destruye al retornar
    // El puntero devuelto apunta a memoria muerta (dangling pointer)
}
```

La opción 1 es la más segura y la más común en C profesional.
