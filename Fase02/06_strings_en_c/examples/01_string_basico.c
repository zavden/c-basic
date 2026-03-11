#include <stdio.h>
#include <string.h>

int main() {
  // En C un string es un array de char terminado en '\0'.
  // No existe un tipo "string" como en Python.

  // Forma más común: entre comillas dobles (el compilador añade \0)
  char saludo[] = "Hola mundo";

  printf("=== String basico ===\n");
  printf("saludo = \"%s\"\n", saludo);
  printf("strlen = %zu (caracteres visibles)\n", strlen(saludo));
  printf("sizeof = %zu (bytes en memoria, incluye \\0)\n", sizeof(saludo));

  // Imprimir carácter por carácter
  printf("\n=== Caracter por caracter ===\n");
  for (int i = 0; saludo[i] != '\0'; i++) {
    printf("  saludo[%d] = '%c' (ASCII %d)\n", i, saludo[i], saludo[i]);
  }

  // Distintas formas de declarar
  printf("\n=== Formas de declarar ===\n");

  char s1[] = "ABC";                    // Array, tamaño deducido (4 bytes)
  char s2[10] = "ABC";                  // Array con espacio extra
  char s3[] = {'X', 'Y', 'Z', '\0'};   // Manual con \0 explícito
  const char *s4 = "Literal";           // Puntero a literal (solo lectura)

  printf("s1 = \"%s\" (sizeof=%zu, strlen=%zu)\n", s1, sizeof(s1), strlen(s1));
  printf("s2 = \"%s\" (sizeof=%zu, strlen=%zu)\n", s2, sizeof(s2), strlen(s2));
  printf("s3 = \"%s\" (sizeof=%zu, strlen=%zu)\n", s3, sizeof(s3), strlen(s3));
  printf("s4 = \"%s\" (sizeof=%zu, strlen=%zu)\n", s4, sizeof(s4), strlen(s4));
  // sizeof(s4) = 8 porque s4 es un puntero, no un array

  // String vacío
  char vacio[] = "";
  printf("\nvacio = \"%s\" (strlen=%zu, sizeof=%zu)\n", vacio, strlen(vacio),
         sizeof(vacio));
  // strlen = 0, sizeof = 1 (solo el \0)

  return 0;
}
