#include <stdio.h>
#include "utils.h"

int main() {
  printf("=== Makefile con variables ===\n\n");

  printf("Suma: %d + %d = %d\n", 10, 20, sumar(10, 20));
  printf("Doble: doble(%d) = %d\n", 7, doble(7));

  saludar("Mundo");

  return 0;
}
