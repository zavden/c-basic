# Arrays Multidimensionales y Punteros a Funciones

## Arrays 2D: Matrices

Un array 2D es un **array de arrays**. Se almacena en memoria de forma contigua, fila tras fila (row-major order):

```c
int matriz[3][4] = {
    {1, 2, 3, 4},     // fila 0
    {5, 6, 7, 8},     // fila 1
    {9, 10, 11, 12}   // fila 2
};
```

En memoria se ve como un bloque lineal:

```
[1][2][3][4][5][6][7][8][9][10][11][12]
|-- fila 0 --|-- fila 1 --|-- fila 2 --|
```

Acceso: `matriz[fila][columna]`

```c
matriz[1][2] = 7;   // Fila 1, columna 2
// Internamente: *(*(matriz + 1) + 2)
// = "avanza 1 fila (4 ints), luego 2 columnas"
```

## Row-major: por qué importa

C almacena las filas una detrás de otra. Esto significa que iterar por filas es rápido (acceso secuencial a memoria) e iterar por columnas es lento (saltos en memoria):

```c
// RÁPIDO: acceso secuencial (cache-friendly)
for (int i = 0; i < filas; i++) {
    for (int j = 0; j < cols; j++) {
        procesar(matriz[i][j]);  // Avanza 4 bytes cada vez
    }
}

// LENTO: saltos en memoria (cache-unfriendly)
for (int j = 0; j < cols; j++) {
    for (int i = 0; i < filas; i++) {
        procesar(matriz[i][j]);  // Salta cols×4 bytes cada vez
    }
}
```

Las GPUs son aún más sensibles a esto: los buffers de texturas, por ejemplo, usan formatos específicos de layout para optimizar el acceso a memoria.

## Pasar matrices a funciones

Para matrices 2D, la función necesita conocer el **número de columnas** (para calcular los saltos entre filas):

```c
// El número de columnas (4) DEBE estar en la declaración
void imprimir_matriz(int mat[][4], int filas) {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < 4; j++) {
            printf("%3d ", mat[i][j]);
        }
        printf("\n");
    }
}
```

## Punteros a Funciones

En C, las funciones también tienen una dirección en memoria. Puedes guardar esa dirección en un **puntero a función** y llamarla a través del puntero. Esto es el mecanismo de **callbacks** en C.

```c
// Declarar un puntero a función:
// tipo_retorno (*nombre)(tipos_parametros)
int (*operacion)(int, int);
```

Se lee: "`operacion` es un puntero a una función que recibe dos `int` y devuelve un `int`".

## Ejemplo de callback

```c
int sumar(int a, int b) { return a + b; }
int restar(int a, int b) { return a - b; }

// Función que recibe OTRA función como argumento
void aplicar(int a, int b, int (*func)(int, int)) {
    printf("Resultado: %d\n", func(a, b));
}

int main() {
    aplicar(10, 3, sumar);   // Resultado: 13
    aplicar(10, 3, restar);  // Resultado: 7
}
```

En Python, esto es trivial (las funciones son objetos de primera clase). En C, necesitas la sintaxis del puntero a función.

## ¿Por qué importan los punteros a funciones?

- **Callbacks en APIs**: WebGPU usa callbacks para reportar errores y resultados asíncronos. Pasas un puntero a tu función de manejo de errores.
- **qsort**: La función de ordenamiento de la librería estándar recibe un puntero a función de comparación.
- **Tablas de funciones**: Arrays de punteros a funciones para implementar menús, máquinas de estados o dispatch tables.

```c
// Array de punteros a funciones (dispatch table):
int (*ops[])(int, int) = {sumar, restar, multiplicar, dividir};
int resultado = ops[opcion](a, b);  // Llama a la función según el índice
```

## `typedef` para simplificar

La sintaxis de punteros a funciones es fea. `typedef` la simplifica:

```c
typedef int (*Operacion)(int, int);

// Ahora 'Operacion' es un tipo que representa un puntero a función
void aplicar(int a, int b, Operacion func) {
    printf("Resultado: %d\n", func(a, b));
}
```

Mucho más legible. Lo verás en todas las APIs profesionales de C.
