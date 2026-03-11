#include <stdio.h>
#include <stdlib.h>

// Crear una matriz 2D dinámica (filas × columnas).
// En el heap se almacena como un array de punteros a filas.

int **crear_matriz(int filas, int cols) {
  // 1. Reservar array de punteros (una por fila)
  int **mat = malloc(filas * sizeof(int *));
  if (mat == NULL) return NULL;

  // 2. Reservar cada fila
  for (int i = 0; i < filas; i++) {
    mat[i] = calloc(cols, sizeof(int));  // calloc: inicializar a 0
    if (mat[i] == NULL) {
      // Si falla, liberar las filas ya reservadas
      for (int j = 0; j < i; j++) {
        free(mat[j]);
      }
      free(mat);
      return NULL;
    }
  }
  return mat;
}

void liberar_matriz(int **mat, int filas) {
  if (mat == NULL) return;
  for (int i = 0; i < filas; i++) {
    free(mat[i]);
  }
  free(mat);
}

void imprimir_matriz(int **mat, int filas, int cols) {
  for (int i = 0; i < filas; i++) {
    for (int j = 0; j < cols; j++) {
      printf("%4d", mat[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int filas = 3, cols = 4;

  printf("=== Matriz dinamica %dx%d ===\n\n", filas, cols);

  int **matriz = crear_matriz(filas, cols);
  if (matriz == NULL) {
    printf("Error al crear la matriz\n");
    return 1;
  }

  // Llenar con valores
  int valor = 1;
  for (int i = 0; i < filas; i++) {
    for (int j = 0; j < cols; j++) {
      matriz[i][j] = valor++;
    }
  }

  printf("Contenido:\n");
  imprimir_matriz(matriz, filas, cols);

  // Acceso: exactamente igual que un array 2D estático
  printf("\nmatriz[1][2] = %d\n", matriz[1][2]);

  // Estructura en memoria:
  // matriz (int**) -> [ptr_fila0] [ptr_fila1] [ptr_fila2]
  //                       |            |            |
  //                       v            v            v
  //                   [1][2][3][4]  [5][6][7][8]  [9][10][11][12]
  printf("\n=== Estructura en memoria ===\n");
  printf("matriz     = %p (array de punteros)\n", (void *)matriz);
  for (int i = 0; i < filas; i++) {
    printf("matriz[%d]  = %p (fila %d)\n", i, (void *)matriz[i], i);
  }

  // Diferencia con array 2D estático:
  // int estatica[3][4]  -> UN bloque contiguo de 48 bytes
  // int **dinamica      -> Un array de punteros + N bloques separados
  // La dinámica NO es contigua entre filas (cada fila puede estar en otro sitio)

  liberar_matriz(matriz, filas);
  printf("\nMatriz liberada correctamente.\n");

  return 0;
}
