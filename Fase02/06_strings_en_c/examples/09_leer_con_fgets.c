#include <stdio.h>
#include <string.h>

int main() {
  // fgets es la forma SEGURA de leer strings del teclado.
  // Siempre respeta el tamaño del buffer.

  char nombre[30];
  char ciudad[30];

  // fgets(buffer, tamaño, stdin)
  // Lee hasta \n o hasta tamaño-1 caracteres (lo que ocurra primero)
  // Siempre pone \0 al final

  printf("=== Lectura segura con fgets ===\n\n");

  printf("Tu nombre: ");
  fgets(nombre, sizeof(nombre), stdin);

  // fgets incluye el \n (Enter) si cabe
  printf("Leido (con \\n): \"%s\"\n", nombre);
  printf("strlen = %zu\n", strlen(nombre));

  // Quitar el \n con strcspn (la forma idiomática)
  nombre[strcspn(nombre, "\n")] = '\0';
  printf("Sin \\n: \"%s\"\n", nombre);
  printf("strlen = %zu\n\n", strlen(nombre));

  printf("Tu ciudad: ");
  fgets(ciudad, sizeof(ciudad), stdin);
  ciudad[strcspn(ciudad, "\n")] = '\0';

  // Construir resultado con snprintf
  char saludo[100];
  snprintf(saludo, sizeof(saludo), "Hola %s de %s!", nombre, ciudad);
  printf("\n%s\n", saludo);

  // Comparar lo que hace scanf vs fgets
  printf("\n=== scanf vs fgets ===\n");
  printf("scanf(\"%%s\", buf):  Lee hasta espacio. Sin limite. PELIGROSO.\n");
  printf("fgets(buf, n, stdin): Lee linea completa. Con limite. SEGURO.\n");
  printf("Usa siempre fgets para entrada del usuario.\n");

  // Verificar si fgets tuvo éxito
  printf("\n=== Verificar exito de fgets ===\n");
  char linea[10];
  printf("Escribe algo (max 9 chars): ");
  if (fgets(linea, sizeof(linea), stdin) != NULL) {
    linea[strcspn(linea, "\n")] = '\0';
    printf("Leido correctamente: \"%s\" (len=%zu)\n", linea, strlen(linea));

    // Si strlen < sizeof(linea)-2, se leyó la línea completa
    // Si strlen == sizeof(linea)-1 y no hay \n, fue truncado
    if (strlen(linea) == sizeof(linea) - 1) {
      printf("Posible truncamiento (el buffer era pequeno).\n");
    }
  } else {
    printf("Error al leer o fin de archivo.\n");
  }

  return 0;
}
