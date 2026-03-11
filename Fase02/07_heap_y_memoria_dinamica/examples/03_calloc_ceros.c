#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  int n = 5;

  // malloc: memoria NO inicializada (basura)
  printf("=== malloc: contiene BASURA ===\n");
  int *con_malloc = malloc(n * sizeof(int));
  if (con_malloc == NULL) return 1;

  printf("Contenido de malloc (sin inicializar):\n");
  for (int i = 0; i < n; i++) {
    printf("  [%d] = %d\n", i, con_malloc[i]);
  }
  printf("(Los valores son residuos de usos anteriores de esa memoria)\n");

  // calloc: memoria inicializada a CERO
  printf("\n=== calloc: inicializado a CERO ===\n");
  int *con_calloc = calloc(n, sizeof(int));
  if (con_calloc == NULL) {
    free(con_malloc);
    return 1;
  }

  printf("Contenido de calloc:\n");
  for (int i = 0; i < n; i++) {
    printf("  [%d] = %d\n", i, con_calloc[i]);
  }
  printf("(Todos son cero, garantizado por calloc)\n");

  // calloc(n, sizeof) vs malloc(n * sizeof)
  printf("\n=== Diferencia de interfaz ===\n");
  printf("malloc(5 * sizeof(int))    -> 20 bytes sin inicializar\n");
  printf("calloc(5, sizeof(int))     -> 20 bytes inicializados a 0\n");

  // Equivalente manual con malloc + memset
  printf("\n=== malloc + memset = calloc manual ===\n");
  int *manual = malloc(n * sizeof(int));
  if (manual == NULL) {
    free(con_malloc);
    free(con_calloc);
    return 1;
  }
  memset(manual, 0, n * sizeof(int));  // Llena con ceros byte a byte

  printf("Contenido de malloc + memset:\n");
  for (int i = 0; i < n; i++) {
    printf("  [%d] = %d\n", i, manual[i]);
  }

  // Caso práctico: contadores inicializados a cero
  printf("\n=== Caso practico: contadores ===\n");
  int *contadores = calloc(26, sizeof(int));  // Un contador por letra
  if (contadores == NULL) {
    free(con_malloc);
    free(con_calloc);
    free(manual);
    return 1;
  }

  const char *texto = "hola mundo";
  for (int i = 0; texto[i] != '\0'; i++) {
    if (texto[i] >= 'a' && texto[i] <= 'z') {
      contadores[texto[i] - 'a']++;
    }
  }

  printf("Frecuencia de letras en \"%s\":\n", texto);
  for (int i = 0; i < 26; i++) {
    if (contadores[i] > 0) {
      printf("  '%c': %d\n", 'a' + i, contadores[i]);
    }
  }

  // Liberar todo
  free(con_malloc);
  free(con_calloc);
  free(manual);
  free(contadores);

  return 0;
}
