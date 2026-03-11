#include <stdio.h>

int main() {
  int a = 15;
  int b = 4;

  printf("a = %d, b = %d\n\n", a, b);

  printf("Suma:           a + b = %d\n", a + b);     // 19
  printf("Resta:          a - b = %d\n", a - b);     // 11
  printf("Multiplicacion: a * b = %d\n", a * b);     // 60
  printf("Division:       a / b = %d\n", a / b);     // 3 (¡trunca!)
  printf("Modulo (resto): a %% b = %d\n", a % b);    // 3

  // NOTA: %% en printf imprime un literal '%'. Un solo % iniciaría
  // un especificador de formato.

  printf("\n--- Trampa de la division entera ---\n");
  printf("15 / 4     = %d   (ambos int -> resultado int, trunca)\n", 15 / 4);
  printf("15.0 / 4   = %.2f (un operando es double -> resultado double)\n",
         15.0 / 4);

  // Prioridad de operadores (igual que en matemáticas):
  // *, /, % se evalúan antes que +, -
  int resultado = 2 + 3 * 4;
  printf("\n2 + 3 * 4 = %d (no 20, porque * va primero)\n", resultado);

  return 0;
}
