#include <stdio.h>
#include <string.h>

int main() {
  // gets() fue ELIMINADA en C11 porque es imposible usarla de forma segura.
  // No tiene parámetro de tamaño: lee hasta \n sin límite.
  // fgets() es la alternativa segura.

  printf("=== gets() vs fgets() ===\n\n");

  // gets() — NUNCA USAR
  // char buffer[10];
  // gets(buffer);  // Si el usuario escribe >9 chars → BUFFER OVERFLOW
  // No hay forma de limitar cuánto lee. Por eso fue eliminada del estándar.

  printf("--- gets() (ELIMINADA en C11) ---\n");
  printf("  char buf[10];\n");
  printf("  gets(buf);  // Lee sin limite -> SIEMPRE vulnerable\n");
  printf("  NO EXISTE forma de usarla de manera segura.\n\n");

  // fgets() — SIEMPRE USAR
  printf("--- fgets() (segura) ---\n");
  char buffer[20];

  printf("Escribe algo (max 19 chars): ");
  if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
    // Quitar \n
    buffer[strcspn(buffer, "\n")] = '\0';
    printf("Leido: \"%s\" (len=%zu)\n\n", buffer, strlen(buffer));
  }

  // scanf("%s") — PELIGROSO sin límite
  printf("--- scanf(\"%%s\") sin limite (PELIGROSO) ---\n");
  printf("  scanf(\"%%s\", buf);  // Lee hasta espacio, sin limite\n");
  printf("  Si el usuario escribe una palabra de 100 chars → overflow\n\n");

  // scanf con límite — ACEPTABLE
  printf("--- scanf con limite (aceptable) ---\n");
  char palabra[10];
  printf("Escribe una palabra (max 9 chars): ");
  scanf("%9s", palabra);  // Límite = sizeof - 1
  printf("Leido: \"%s\"\n\n", palabra);

  // Limpiar el buffer de stdin después de scanf
  int c;
  while ((c = getchar()) != '\n' && c != EOF);

  // Comparación
  printf("=== Resumen ===\n");
  printf("  gets(buf)           -> NUNCA (eliminada en C11)\n");
  printf("  scanf(\"%%s\", buf)    -> NUNCA sin limite de ancho\n");
  printf("  scanf(\"%%9s\", buf)   -> OK (pero no lee espacios)\n");
  printf("  fgets(buf, sz, in)  -> SIEMPRE (lee linea completa, con limite)\n");

  return 0;
}
