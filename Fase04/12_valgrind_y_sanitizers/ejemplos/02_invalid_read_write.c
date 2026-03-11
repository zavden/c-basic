#include <stdio.h>
#include <stdlib.h>

// Invalid read y invalid write: acceso fuera de límites.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 02_invalid_read_write.c -o 02
//   valgrind ./02
//
// Valgrind reportará:
//   Invalid write of size 4
//   Invalid read of size 4

int main() {
  printf("=== Invalid read / write ===\n\n");

  int *arr = malloc(5 * sizeof(int));
  if (arr == NULL) return 1;

  // Escritura válida
  for (int i = 0; i < 5; i++) {
    arr[i] = i * 100;
  }

  // Invalid write: arr[5] está fuera del bloque (0-4 son válidos)
  arr[5] = 999;  // BUG: 1 posición después del final
  printf("Escribimos arr[5] = 999 (fuera de limites!)\n");

  // Invalid read: arr[5] está fuera del bloque
  printf("arr[5] = %d (lectura fuera de limites!)\n", arr[5]);  // BUG

  // Invalid read: arr[-1] antes del inicio
  printf("arr[-1] = %d (antes del inicio!)\n", arr[-1]);  // BUG

  free(arr);

  printf("\nEste programa parece funcionar, pero Valgrind\n");
  printf("detecta los accesos invalidos.\n");
  return 0;
}

// CORRECCIÓN: solo acceder a arr[0] hasta arr[4]
