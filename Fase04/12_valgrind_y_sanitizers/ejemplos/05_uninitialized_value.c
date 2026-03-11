#include <stdio.h>
#include <stdlib.h>

// Uso de valores no inicializados.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 05_uninitialized_value.c -o 05
//   valgrind --track-origins=yes ./05
//
// Valgrind reportará:
//   Conditional jump or move depends on uninitialised value(s)
//   Use of uninitialised value of size 8

int clasificar(int valor) {
  if (valor > 0)      return 1;
  else if (valor < 0) return -1;
  else                return 0;
}

int main() {
  printf("=== Valores no inicializados ===\n\n");

  // 1. Variable local no inicializada
  int x;  // Contiene basura
  printf("x (sin inicializar) = %d\n", x);  // BUG: lee basura

  // 2. Condicional con valor no inicializado
  int clase = clasificar(x);  // BUG: x es basura
  printf("clasificar(x) = %d\n", clase);

  // 3. malloc no inicializa a cero
  int *arr = malloc(5 * sizeof(int));
  if (arr == NULL) return 1;

  printf("\nmalloc (sin inicializar):\n");
  for (int i = 0; i < 5; i++) {
    printf("  arr[%d] = %d\n", i, arr[i]);  // BUG: valores basura
  }

  // Usar valor no inicializado en cálculo
  int suma = 0;
  for (int i = 0; i < 5; i++) {
    suma += arr[i];  // BUG: sumando basura
  }
  printf("Suma de basura = %d\n", suma);

  free(arr);

  // VERSIÓN CORRECTA: calloc inicializa a cero
  printf("\n--- Correcto: calloc ---\n");
  int *arr2 = calloc(5, sizeof(int));
  if (arr2 == NULL) return 1;

  for (int i = 0; i < 5; i++) {
    printf("  arr2[%d] = %d\n", i, arr2[i]);  // Siempre 0
  }
  free(arr2);

  // VERSIÓN CORRECTA: inicializar variables
  int y = 0;
  printf("\ny (inicializada) = %d\n", y);

  return 0;
}

// CORRECCIONES:
// 1. Siempre inicializar variables: int x = 0;
// 2. Usar calloc en vez de malloc si necesitas ceros
// 3. O usar memset(arr, 0, n * sizeof(int)) después de malloc
