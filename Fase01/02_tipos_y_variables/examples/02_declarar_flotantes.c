#include <stdio.h>

int main() {
  // float: precisión simple (~7 dígitos significativos, 4 bytes)
  // double: precisión doble (~15 dígitos significativos, 8 bytes)
  // En Python todos los decimales son double internamente.

  float pi_aprox = 3.14159f;    // La 'f' al final indica que es float
  double pi_preciso = 3.141592653589793;

  printf("float  pi = %.7f\n", pi_aprox);    // 7 decimales
  printf("double pi = %.15f\n", pi_preciso); // 15 decimales

  // Observa: float pierde precisión después del dígito 7 aprox.
  // double mantiene precisión hasta ~15 dígitos.
  // Para cálculos científicos o GPU, double suele ser preferible.

  // Trampa: la división entera vs. decimal
  printf("\n--- Division entera vs decimal ---\n");
  printf("7 / 2   = %d (division entera, trunca)\n", 7 / 2);
  printf("7.0 / 2 = %f (al menos un decimal, resultado decimal)\n", 7.0 / 2);

  return 0;
}
