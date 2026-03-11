#include <stdio.h>
#include <stdlib.h>

// Heap buffer overflow detectado por AddressSanitizer.
// Verificar con:
//   gcc -g -O0 -fsanitize=address -std=c11 07_asan_heap_overflow.c -o 07
//   ./07
//
// ASan reportará:
//   heap-buffer-overflow on address 0x...
//   WRITE of size 4

int main() {
  printf("=== ASan: heap buffer overflow ===\n\n");

  int *arr = malloc(5 * sizeof(int));
  if (arr == NULL) return 1;

  // Escritura válida
  for (int i = 0; i < 5; i++) {
    arr[i] = i + 1;
  }

  printf("Array valido: ");
  for (int i = 0; i < 5; i++) printf("%d ", arr[i]);
  printf("\n");

  // BUG: escribir más allá del final del buffer
  printf("\nEscribiendo fuera de limites...\n");
  arr[5] = 666;   // 1 posición después del final
  arr[10] = 999;  // 5 posiciones después del final

  printf("arr[5] = %d (fuera de limites!)\n", arr[5]);

  free(arr);
  return 0;
}

// ASan detecta esto INMEDIATAMENTE y aborta con un reporte detallado.
// Valgrind también lo detecta, pero ASan es más rápido.
//
// CORRECCIÓN: solo acceder a índices 0..4
