#include <stdio.h>

// Un array 2D es un array de arrays.
// Se almacena contiguo en memoria: fila 0, fila 1, fila 2... (row-major)

void imprimir_matriz(int filas, int cols, int mat[][4]) {
  // El número de columnas DEBE estar en la declaración del parámetro
  // para que el compilador calcule el stride entre filas.
  for (int i = 0; i < filas; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%4d", mat[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Declarar e inicializar una matriz 3x4
  int matriz[3][4] = {
      {1, 2, 3, 4},
      {5, 6, 7, 8},
      {9, 10, 11, 12}
  };

  printf("=== Matriz 3x4 ===\n");
  imprimir_matriz(3, 4, matriz);

  // Acceso: matriz[fila][columna]
  printf("\n=== Acceso individual ===\n");
  printf("matriz[0][0] = %d (esquina superior izquierda)\n", matriz[0][0]);
  printf("matriz[1][2] = %d (fila 1, col 2)\n", matriz[1][2]);
  printf("matriz[2][3] = %d (esquina inferior derecha)\n", matriz[2][3]);

  // En memoria es CONTIGUO (row-major):
  // [1][2][3][4] [5][6][7][8] [9][10][11][12]
  printf("\n=== Memoria contigua (row-major) ===\n");
  int *plano = (int *)matriz;  // Tratar como array 1D
  int total = 3 * 4;
  for (int i = 0; i < total; i++) {
    printf("plano[%2d] = %2d  (fila %d, col %d)\n", i, plano[i], i / 4,
           i % 4);
  }

  // Equivalencia con punteros:
  // matriz[i][j] == *(*(matriz + i) + j)
  // matriz[i][j] == *((int*)matriz + i * COLS + j)
  printf("\n=== Equivalencia con aritmetica de punteros ===\n");
  printf("matriz[1][2]                    = %d\n", matriz[1][2]);
  printf("*(*(matriz + 1) + 2)            = %d\n", *(*(matriz + 1) + 2));
  printf("*((int*)matriz + 1 * 4 + 2)     = %d\n",
         *((int *)matriz + 1 * 4 + 2));

  // sizeof de la matriz
  printf("\n=== sizeof ===\n");
  printf("sizeof(matriz)     = %zu bytes (todo: 3x4x4)\n", sizeof(matriz));
  printf("sizeof(matriz[0])  = %zu bytes (una fila: 4x4)\n",
         sizeof(matriz[0]));
  printf("sizeof(matriz[0][0]) = %zu bytes (un int)\n",
         sizeof(matriz[0][0]));
  printf("Filas = %zu\n", sizeof(matriz) / sizeof(matriz[0]));
  printf("Cols  = %zu\n", sizeof(matriz[0]) / sizeof(matriz[0][0]));

  return 0;
}
