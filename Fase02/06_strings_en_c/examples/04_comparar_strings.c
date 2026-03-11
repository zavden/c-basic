#include <stdio.h>
#include <string.h>

int main() {
  // En C, == compara DIRECCIONES de memoria, NO contenido.
  // Para comparar contenido de strings, usa strcmp().

  char s1[] = "Hola";
  char s2[] = "Hola";

  printf("=== == compara direcciones (MAL para strings) ===\n");
  printf("s1 = \"%s\" en direccion %p\n", s1, (void *)s1);
  printf("s2 = \"%s\" en direccion %p\n", s2, (void *)s2);

  if (s1 == s2) {
    printf("s1 == s2: SI (mismo lugar en memoria)\n");
  } else {
    printf("s1 == s2: NO (distinto lugar en memoria)\n");
    printf("  Son arrays separados, aunque tengan el mismo contenido.\n");
  }

  printf("\n=== strcmp compara contenido (CORRECTO) ===\n");
  int resultado = strcmp(s1, s2);
  printf("strcmp(\"%s\", \"%s\") = %d\n", s1, s2, resultado);
  if (resultado == 0) {
    printf("  Son IGUALES en contenido.\n");
  }

  // strcmp devuelve:
  //   < 0 si s1 va antes que s2 (orden lexicográfico/ASCII)
  //   0   si son iguales
  //   > 0 si s1 va después que s2
  printf("\n=== Orden lexicografico ===\n");
  printf("strcmp(\"abc\", \"abd\") = %d (abc < abd)\n", strcmp("abc", "abd"));
  printf("strcmp(\"abd\", \"abc\") = %d (abd > abc)\n", strcmp("abd", "abc"));
  printf("strcmp(\"abc\", \"abc\") = %d (iguales)\n", strcmp("abc", "abc"));
  printf("strcmp(\"A\", \"a\")     = %d (A=%d < a=%d en ASCII)\n",
         strcmp("A", "a"), 'A', 'a');

  // strncmp: comparar solo los primeros n caracteres
  printf("\n=== strncmp: comparar parcialmente ===\n");
  printf("strncmp(\"Hola mundo\", \"Hola cruel\", 4) = %d (primeros 4 iguales)\n",
         strncmp("Hola mundo", "Hola cruel", 4));
  printf("strncmp(\"Hola mundo\", \"Hola cruel\", 5) = %d (5to caracter difiere)\n",
         strncmp("Hola mundo", "Hola cruel", 5));

  // Caso práctico: comparar con un valor conocido
  printf("\n=== Caso practico: verificar comando ===\n");
  const char *comando = "salir";

  if (strcmp(comando, "salir") == 0) {
    printf("  Comando reconocido: SALIR\n");
  } else if (strcmp(comando, "ayuda") == 0) {
    printf("  Comando reconocido: AYUDA\n");
  } else {
    printf("  Comando no reconocido: \"%s\"\n", comando);
  }

  return 0;
}
