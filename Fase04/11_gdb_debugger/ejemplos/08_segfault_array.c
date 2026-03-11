#include <stdio.h>

// BUG INTENCIONAL: acceso fuera de límites de un array.
// El programa puede crashear o corromper datos silenciosamente.
//
// Sesión sugerida:
//   (gdb) run
//   (gdb) bt
//   (gdb) frame 0
//   (gdb) print i
//   (gdb) print n
//   → i >= n significa que accedemos fuera del array

void llenar_array(int *arr, int n) {
  for (int i = 0; i <= n; i++) {  // BUG: <= en vez de <
    arr[i] = i * 10;              // Cuando i == n, acceso fuera de límites
  }
}

void imprimir_array(const int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("arr[%d] = %d\n", i, arr[i]);
  }
}

int main() {
  printf("=== Segfault por acceso fuera de limites ===\n\n");

  int arr[5];
  int n = 5;

  // BUG: llenar_array escribe arr[5] que no existe
  llenar_array(arr, n);
  imprimir_array(arr, n);

  printf("\nEste programa tiene un bug sutil.\n");
  printf("arr[5] no existe, pero el programa\n");
  printf("podria no crashear (undefined behavior).\n");

  return 0;
}

// CORRECCIÓN: cambiar <= por < en llenar_array:
//   for (int i = 0; i < n; i++) {
