#include <stdio.h>
#include <string.h>

int main() {
  printf("=============================\n");
  printf("  CATALOGO DE ERRORES CON\n");
  printf("  STRINGS EN C\n");
  printf("=============================\n\n");

  // Error 1: Comparar con == en vez de strcmp
  printf("--- Error 1: Comparar con == ---\n");
  char s1[] = "Hola";
  char s2[] = "Hola";

  if (s1 == s2) {
    printf("  s1 == s2: SI\n");
  } else {
    printf("  s1 == s2: NO (compara direcciones, no contenido!)\n");
  }
  if (strcmp(s1, s2) == 0) {
    printf("  strcmp: SI son iguales (CORRECTO)\n");
  }

  // Error 2: Buffer overflow con strcpy
  printf("\n--- Error 2: Buffer overflow ---\n");
  char mini[5];
  // strcpy(mini, "Este texto es demasiado largo");  // OVERFLOW!
  strncpy(mini, "Este texto es demasiado largo", sizeof(mini) - 1);
  mini[sizeof(mini) - 1] = '\0';
  printf("  Buffer de 5: \"%s\" (truncado con strncpy)\n", mini);

  // Error 3: Olvidar \0 con strncpy
  printf("\n--- Error 3: strncpy no pone \\0 ---\n");
  char buf[4];
  strncpy(buf, "ABCDEF", sizeof(buf));
  // buf NO tiene \0! Necesitas ponerlo manualmente:
  buf[sizeof(buf) - 1] = '\0';
  printf("  Con \\0 manual: \"%s\"\n", buf);
  printf("  Sin \\0: leeria basura mas alla del buffer.\n");

  // Error 4: Modificar un string literal
  printf("\n--- Error 4: Modificar literal ---\n");
  // char *literal = "Hola";
  // literal[0] = 'M';  // CRASH: Segmentation fault
  printf("  char *s = \"literal\"; s[0]='X'; -> SEGFAULT\n");
  printf("  Solucion: usar char s[] = \"literal\";\n");

  // Error 5: sizeof de un puntero a string
  printf("\n--- Error 5: sizeof de puntero ---\n");
  const char *ptr = "Hola mundo";
  printf("  strlen(ptr) = %zu (correcto: longitud del string)\n",
         strlen(ptr));
  printf("  sizeof(ptr) = %zu (INCORRECTO: tamano del puntero!)\n",
         sizeof(ptr));
  char arr[] = "Hola mundo";
  printf("  sizeof(arr) = %zu (correcto: tamano del array)\n", sizeof(arr));

  // Error 6: No quitar \n de fgets
  printf("\n--- Error 6: \\n de fgets ---\n");
  printf("  fgets incluye \\n al final del string.\n");
  printf("  Si comparas con strcmp, \"Hola\\n\" != \"Hola\".\n");
  printf("  Solucion: buf[strcspn(buf, \"\\n\")] = '\\0';\n");

  // Error 7: Usar gets() (eliminada en C11)
  printf("\n--- Error 7: gets() ---\n");
  printf("  gets() fue ELIMINADA del estandar C11.\n");
  printf("  No tiene limite de tamano -> siempre causa overflow.\n");
  printf("  Usa fgets(buf, sizeof(buf), stdin) en su lugar.\n");

  // Error 8: Concatenar sin espacio suficiente
  printf("\n--- Error 8: strcat sin espacio ---\n");
  char pequeno[10] = "Hola";
  // strcat(pequeno, " mundo cruel infinito");  // OVERFLOW
  size_t espacio = sizeof(pequeno) - strlen(pequeno) - 1;
  strncat(pequeno, " mundo cruel", espacio);
  printf("  Con strncat: \"%s\" (truncado al espacio disponible)\n", pequeno);

  // Resumen
  printf("\n=============================\n");
  printf("  REGLAS DE ORO\n");
  printf("=============================\n");
  printf("1. Compara con strcmp, NUNCA con ==\n");
  printf("2. Usa snprintf en vez de sprintf/strcpy/strcat\n");
  printf("3. Usa fgets en vez de gets/scanf(%%s)\n");
  printf("4. Literales son const: no los modifiques\n");
  printf("5. strncpy NO garantiza \\0: ponlo tu\n");
  printf("6. sizeof(ptr) != strlen(ptr)\n");
  printf("7. Siempre verifica espacio antes de escribir\n");

  return 0;
}
