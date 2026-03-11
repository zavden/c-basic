#include <stdio.h>
#include <stdlib.h>

int main() {
  // free() devuelve la memoria al sistema.
  // Después de free, el puntero es INVÁLIDO (dangling pointer).

  printf("=== Ciclo de vida: malloc -> usar -> free ===\n");

  int *ptr = malloc(sizeof(int));
  if (ptr == NULL) return 1;

  *ptr = 42;
  printf("1. Reservado: *ptr = %d (direccion: %p)\n", *ptr, (void *)ptr);

  free(ptr);
  printf("2. Liberado. ptr sigue valiendo %p pero ya NO es valido.\n",
         (void *)ptr);

  // ptr = NULL para evitar uso accidental
  ptr = NULL;
  printf("3. ptr = NULL. Ahora es seguro.\n");

  // free(NULL) es seguro (no hace nada)
  printf("\n=== free(NULL) es seguro ===\n");
  free(ptr);  // No pasa nada
  printf("free(NULL) ejecutado sin problemas.\n");

  // Liberar múltiples bloques
  printf("\n=== Liberar multiples bloques ===\n");
  int *a = malloc(100 * sizeof(int));
  int *b = malloc(200 * sizeof(int));
  int *c = malloc(300 * sizeof(int));

  if (a == NULL || b == NULL || c == NULL) {
    // Si alguno falla, liberar los que sí se reservaron
    free(a);  // free(NULL) es seguro si a era NULL
    free(b);
    free(c);
    printf("Error al reservar memoria.\n");
    return 1;
  }

  printf("a = %p (100 ints)\n", (void *)a);
  printf("b = %p (200 ints)\n", (void *)b);
  printf("c = %p (300 ints)\n", (void *)c);

  // Usar...
  a[0] = 1;
  b[0] = 2;
  c[0] = 3;

  // Liberar en cualquier orden (no tiene que ser inverso)
  free(b);
  b = NULL;
  free(a);
  a = NULL;
  free(c);
  c = NULL;
  printf("Todos liberados correctamente.\n");

  // Patrón recomendado: macro FREE_SAFE
  printf("\n=== Patron FREE_SAFE ===\n");
  printf("  #define FREE_SAFE(p) do { free(p); (p) = NULL; } while(0)\n");
  printf("  Libera y pone a NULL en una sola linea.\n");

  return 0;
}
