#include <stdio.h>
#include <stdlib.h>

// Double free: liberar la misma memoria dos veces.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 04_double_free.c -o 04
//   valgrind ./04
//
// Valgrind reportará:
//   Invalid free() / delete / delete[] / realloc()
//
// NOTA: este programa puede CRASHEAR incluso sin Valgrind.

int main() {
  printf("=== Double free ===\n\n");

  int *ptr = malloc(sizeof(int));
  if (ptr == NULL) return 1;

  *ptr = 42;
  printf("*ptr = %d\n", *ptr);

  // Primera liberación: correcta
  free(ptr);
  printf("Primera free: OK\n");

  // Segunda liberación: BUG
  // free(ptr);  // DESCOMENTAR para ver el error
  // printf("Segunda free: CRASH o corrupcion del heap!\n");

  // Versión segura con NULL:
  ptr = NULL;
  free(ptr);  // free(NULL) es seguro: no hace nada
  printf("free(NULL): seguro, no hace nada\n");

  // Ejemplo más sutil: dos punteros a la misma memoria
  printf("\n--- Caso sutil ---\n");
  int *a = malloc(sizeof(int));
  int *b = a;  // b apunta a la misma memoria que a

  *a = 100;
  printf("*a = %d, *b = %d (misma memoria)\n", *a, *b);

  free(a);
  a = NULL;
  // free(b);  // DESCOMENTAR: double free! b apunta a memoria ya liberada
  // b = NULL;

  printf("Liberado via 'a'. No liberar via 'b'.\n");

  return 0;
}

// CORRECCIÓN:
// 1. Asignar NULL después de free
// 2. Tener claro el "ownership": solo un puntero es el dueño
