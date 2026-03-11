#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Crear un array de strings en el heap.
  // Cada string tiene su propia reserva de tamaño exacto.
  // Equivale a: lista = ["Ana", "Pedro", "Maria"] en Python.

  int n = 4;
  const char *nombres_fijos[] = {"Ana", "Pedro", "Maria", "Carlos"};

  // 1. Reservar el array de punteros (char**)
  char **nombres = malloc(n * sizeof(char *));
  if (nombres == NULL) return 1;

  // 2. Reservar cada string individualmente
  printf("=== Reservar array de strings en heap ===\n");
  for (int i = 0; i < n; i++) {
    size_t len = strlen(nombres_fijos[i]) + 1;  // +1 para \0
    nombres[i] = malloc(len);
    if (nombres[i] == NULL) {
      // Liberar los que ya se reservaron
      for (int j = 0; j < i; j++) {
        free(nombres[j]);
      }
      free(nombres);
      return 1;
    }
    strcpy(nombres[i], nombres_fijos[i]);
    printf("  nombres[%d] = \"%s\" (%zu bytes en %p)\n", i, nombres[i], len,
           (void *)nombres[i]);
  }

  // 3. Usar
  printf("\n=== Lista de nombres ===\n");
  for (int i = 0; i < n; i++) {
    printf("  %d. %s\n", i + 1, nombres[i]);
  }

  // Los strings son mutables (están en heap)
  printf("\n=== Modificar un nombre ===\n");
  // Liberar el viejo y reservar uno nuevo
  free(nombres[1]);
  nombres[1] = malloc(strlen("Pablo") + 1);
  if (nombres[1] != NULL) {
    strcpy(nombres[1], "Pablo");
  }

  for (int i = 0; i < n; i++) {
    printf("  %d. %s\n", i + 1, nombres[i]);
  }

  // 4. Liberar TODO en orden inverso: primero los strings, luego el array
  printf("\n=== Liberar memoria ===\n");
  for (int i = 0; i < n; i++) {
    printf("  free(nombres[%d]) = \"%s\"\n", i, nombres[i]);
    free(nombres[i]);
    nombres[i] = NULL;
  }
  free(nombres);
  nombres = NULL;
  printf("Todo liberado correctamente.\n");

  // Diagrama de la estructura en memoria:
  //
  // nombres (char**) en heap:
  //   [ptr0] [ptr1] [ptr2] [ptr3]
  //     |      |      |      |
  //     v      v      v      v
  //   "Ana"  "Pedro" "Maria" "Carlos"  (cada uno en su propio bloque del heap)
  //
  // Liberar:
  //   1. free cada string (los bloques pequeños)
  //   2. free el array de punteros (el bloque grande)

  return 0;
}
