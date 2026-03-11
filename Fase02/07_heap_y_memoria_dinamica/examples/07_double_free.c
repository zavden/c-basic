#include <stdio.h>
#include <stdlib.h>

int main() {
  // Double free: liberar el mismo bloque DOS veces.
  // Corrompe las estructuras internas del gestor de memoria del heap.
  // Puede causar: crash, corrupción silenciosa, o vulnerabilidad de seguridad.

  printf("=== Double Free (COMENTADO para seguridad) ===\n\n");

  int *ptr = malloc(sizeof(int));
  if (ptr == NULL) return 1;

  *ptr = 42;
  printf("1. Reservado: *ptr = %d\n", *ptr);

  free(ptr);
  printf("2. Liberado correctamente.\n");

  // === DOUBLE FREE: NUNCA HAGAS ESTO ===
  // free(ptr);  // CRASH o corrupción del heap
  // El gestor de memoria intenta liberar un bloque que ya está libre.
  // Puede:
  //   - Abortar con "double free or corruption"
  //   - Corromper la lista de bloques libres silenciosamente
  //   - Crear una vulnerabilidad explotable

  printf("3. Si hicieramos free(ptr) otra vez:\n");
  printf("   -> 'double free or corruption (fasttop)' en Linux\n");
  printf("   -> El programa aborta con SIGABRT\n\n");

  // === PREVENCIÓN ===
  printf("=== Prevencion: ptr = NULL despues de free ===\n");

  int *seguro = malloc(sizeof(int));
  if (seguro == NULL) return 1;
  *seguro = 99;

  free(seguro);
  seguro = NULL;  // Clave: anular el puntero

  // Ahora si hacemos free otra vez, es seguro:
  free(seguro);  // free(NULL) = no-op, no pasa nada
  printf("free(NULL) ejecutado sin problemas.\n");

  // Otro escenario: dos punteros al mismo bloque
  printf("\n=== Peligro: dos punteros al mismo bloque ===\n");
  int *a = malloc(sizeof(int));
  if (a == NULL) return 1;
  int *b = a;  // b apunta al MISMO bloque que a

  printf("a = %p, b = %p (mismo bloque)\n", (void *)a, (void *)b);

  free(a);
  a = NULL;
  printf("Despues de free(a): a = NULL\n");
  printf("Pero b sigue apuntando al bloque liberado!\n");
  printf("b = %p (dangling pointer)\n", (void *)b);
  // free(b);  // DOUBLE FREE: b apunta al bloque ya liberado por a
  // *b = 42;  // USE-AFTER-FREE: el bloque ya no es nuestro

  printf("Solucion: documentar quien es 'dueno' de cada bloque.\n");

  return 0;
}
