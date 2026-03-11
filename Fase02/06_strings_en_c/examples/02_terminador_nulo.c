#include <stdio.h>
#include <string.h>

int main() {
  // El terminador nulo '\0' (valor numérico 0) marca el final del string.
  // Sin él, las funciones de string no saben dónde parar.

  char s[] = "Hola";

  printf("=== Inspeccionar cada byte incluyendo \\0 ===\n");
  // sizeof nos da el tamaño real (incluyendo \0)
  for (size_t i = 0; i < sizeof(s); i++) {
    if (s[i] == '\0') {
      printf("  s[%zu] = '\\0' (ASCII 0) <- TERMINADOR\n", i);
    } else {
      printf("  s[%zu] = '%c'  (ASCII %d)\n", i, s[i], s[i]);
    }
  }

  // ¿Qué pasa sin \0?
  printf("\n=== Array SIN terminador (peligro) ===\n");
  char no_string[] = {'A', 'B', 'C'};  // Sin '\0'
  printf("sizeof(no_string) = %zu\n", sizeof(no_string));
  // strlen(no_string) sería PELIGROSO: recorrería memoria hasta encontrar
  // un 0 por casualidad, leyendo basura.
  printf("(No llamamos strlen porque no hay \\0: leeria basura)\n");

  // Array CON terminador explícito
  char con_nulo[] = {'A', 'B', 'C', '\0'};
  printf("\n=== Array CON terminador explicito ===\n");
  printf("con_nulo = \"%s\" (strlen=%zu)\n", con_nulo, strlen(con_nulo));

  // Poner \0 en medio "corta" el string para las funciones
  printf("\n=== \\0 en medio del string ===\n");
  char mensaje[] = "Hola mundo cruel";
  printf("Antes: \"%s\" (strlen=%zu)\n", mensaje, strlen(mensaje));

  mensaje[4] = '\0';  // Pone \0 donde estaba el espacio
  printf("Despues de mensaje[4]='\\0': \"%s\" (strlen=%zu)\n", mensaje,
         strlen(mensaje));
  // printf solo ve "Hola" porque para en \0
  // Pero los bytes después siguen ahí en memoria:
  printf("Pero en memoria sigue: ");
  for (size_t i = 0; i < 17; i++) {
    printf("%c", mensaje[i] == '\0' ? '.' : mensaje[i]);
  }
  printf("\n(Los puntos son \\0)\n");

  // Importancia: si olvidas \0, todo se rompe
  printf("\n=== Conclusion ===\n");
  printf("Sin \\0, printf, strlen, strcmp, strcpy... todas leen basura.\n");
  printf("Siempre asegurate de que tus strings terminen en \\0.\n");

  return 0;
}
