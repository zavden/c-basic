#include <stdio.h>
#include "utils.h"

int sumar(int a, int b) {
  return a + b;
}

int doble(int x) {
  return x * 2;
}

void saludar(const char *nombre) {
  printf("Hola, %s!\n", nombre);
}
