#include <stdio.h>
#include <ctype.h>

int main() {
  // Un string es un array de char, y como todo array en C,
  // se puede recorrer con un puntero que avanza.
  // Es la forma más "C" de trabajar con strings.

  char texto[] = "Hola Mundo 2024!";

  // Método 1: índice (familiar)
  printf("=== Recorrer con indice ===\n");
  for (int i = 0; texto[i] != '\0'; i++) {
    printf("'%c' ", texto[i]);
  }
  printf("\n");

  // Método 2: puntero (idiomático en C)
  printf("\n=== Recorrer con puntero ===\n");
  for (char *p = texto; *p != '\0'; p++) {
    printf("'%c' ", *p);
  }
  printf("\n");

  // Forma compacta: *p es falsy cuando *p == '\0' (valor 0)
  printf("\n=== Forma compacta: while (*p) ===\n");
  char *p = texto;
  while (*p) {
    printf("'%c' ", *p++);  // Imprime *p y luego avanza p
  }
  printf("\n");

  // Contar tipos de caracteres con puntero
  printf("\n=== Analizar string con puntero ===\n");
  int letras = 0, digitos = 0, espacios = 0, otros = 0;

  for (const char *c = texto; *c; c++) {
    if (isalpha(*c))
      letras++;
    else if (isdigit(*c))
      digitos++;
    else if (isspace(*c))
      espacios++;
    else
      otros++;
  }

  printf("Texto: \"%s\"\n", texto);
  printf("  Letras:   %d\n", letras);
  printf("  Digitos:  %d\n", digitos);
  printf("  Espacios: %d\n", espacios);
  printf("  Otros:    %d\n", otros);

  // Implementar strlen con puntero
  printf("\n=== strlen implementado con puntero ===\n");
  const char *inicio = texto;
  const char *fin = texto;
  while (*fin) fin++;  // Avanza hasta \0

  printf("strlen(\"%s\") = %td\n", texto, fin - inicio);

  // Copiar string con punteros (cómo funciona strcpy internamente)
  printf("\n=== Copiar con punteros ===\n");
  char copia[50];
  char *dest = copia;
  const char *src = texto;

  while (*src) {
    *dest = *src;
    dest++;
    src++;
  }
  *dest = '\0';  // No olvidar el terminador

  printf("Original: \"%s\"\n", texto);
  printf("Copia:    \"%s\"\n", copia);

  // Versión ultra-compacta (idioma clásico de C):
  // while ((*dest++ = *src++));
  // Copia, avanza ambos punteros, y para cuando copia \0 (que es 0 = false)

  return 0;
}
