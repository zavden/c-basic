#include "math_ops.h"

int sumar(int a, int b) { return a + b; }

int multiplicar(int a, int b) { return a * b; }

int potencia(int base, int exp) {
  int resultado = 1;
  for (int i = 0; i < exp; i++) {
    resultado *= base;
  }
  return resultado;
}
