#include <stdio.h>
#include "display.h"

void mostrar_resultado(const char *operacion, float resultado) {
  printf("  %s = %.2f\n", operacion, resultado);
}

void mostrar_menu(void) {
  printf("=== Calculadora Basica ===\n");
  printf("Operaciones: +, -, *, /\n");
}
