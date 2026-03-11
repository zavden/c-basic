#include <stdio.h>
#include <string.h>

void funcion(char s[]) {
  // Dentro de una función, s es un puntero (decay)
  printf("  Dentro de funcion:\n");
  printf("    strlen(s) = %zu (longitud logica)\n", strlen(s));
  printf("    sizeof(s) = %zu (tamano del PUNTERO, no del array)\n",
         sizeof(s));
}

int main() {
  // strlen: cuenta caracteres hasta \0 (NO incluye \0)
  // sizeof: tamaño en bytes del array completo (SÍ incluye \0)

  char s1[] = "Hola";
  char s2[20] = "Hola";
  const char *s3 = "Hola";

  printf("=== strlen vs sizeof ===\n\n");

  printf("char s1[] = \"Hola\":\n");
  printf("  strlen(s1) = %zu (4 caracteres visibles)\n", strlen(s1));
  printf("  sizeof(s1) = %zu (5 bytes: 4 chars + \\0)\n\n", sizeof(s1));

  printf("char s2[20] = \"Hola\":\n");
  printf("  strlen(s2) = %zu (sigue siendo 4 caracteres)\n", strlen(s2));
  printf("  sizeof(s2) = %zu (20 bytes reservados, independiente del contenido)\n\n",
         sizeof(s2));

  printf("const char *s3 = \"Hola\":\n");
  printf("  strlen(s3) = %zu (4 caracteres)\n", strlen(s3));
  printf("  sizeof(s3) = %zu (tamano del PUNTERO, no del string!)\n\n",
         sizeof(s3));

  // La trampa en funciones
  printf("=== sizeof en funciones (la trampa) ===\n");
  printf("  Fuera de funcion:\n");
  printf("    strlen(s1) = %zu\n", strlen(s1));
  printf("    sizeof(s1) = %zu\n", sizeof(s1));
  funcion(s1);

  // Caso práctico: calcular espacio disponible
  printf("\n=== Espacio disponible en un buffer ===\n");
  char buffer[50] = "Hola";
  size_t usado = strlen(buffer);           // 4
  size_t total = sizeof(buffer);           // 50
  size_t disponible = total - usado - 1;   // -1 para el \0

  printf("buffer[50] = \"%s\"\n", buffer);
  printf("  Usado: %zu chars\n", usado);
  printf("  Total: %zu bytes\n", total);
  printf("  Disponible: %zu chars mas\n", disponible);

  return 0;
}
