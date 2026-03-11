#include <stdio.h>
#include <stdlib.h>

// Memory leak básico: malloc sin free.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 01_memory_leak_basico.c -o 01
//   valgrind --leak-check=full ./01
//
// Valgrind reportará:
//   definitely lost: 40 bytes in 1 blocks
//   (10 ints * 4 bytes = 40 bytes)

int *crear_array(int n) {
  int *arr = malloc((size_t)n * sizeof(int));
  if (arr == NULL) return NULL;
  for (int i = 0; i < n; i++) {
    arr[i] = i * 10;
  }
  return arr;
}

void imprimir_array(const int *arr, int n) {
  printf("Array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  printf("=== Memory leak basico ===\n\n");

  // Caso 1: leak (falta free)
  int *datos = crear_array(10);
  if (datos != NULL) {
    imprimir_array(datos, 10);
    // BUG: falta free(datos)
  }

  // Caso 2: correcto (tiene free)
  int *otros = crear_array(5);
  if (otros != NULL) {
    imprimir_array(otros, 5);
    free(otros);  // Correcto
  }

  printf("\nPrograma terminado.\n");
  printf("Ejecuta con: valgrind --leak-check=full ./01\n");
  return 0;
}

// CORRECCIÓN: agregar free(datos) después de usarlo
