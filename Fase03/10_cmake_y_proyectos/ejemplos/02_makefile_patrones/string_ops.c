#include <stdio.h>
#include "string_ops.h"

void imprimir_mayusculas(const char *s) {
  printf("MAYUSCULAS: ");
  for (int i = 0; s[i] != '\0'; i++) {
    char c = s[i];
    if (c >= 'a' && c <= 'z') c -= 32;
    putchar(c);
  }
  putchar('\n');
}

int longitud(const char *s) {
  int len = 0;
  while (s[len] != '\0') len++;
  return len;
}
