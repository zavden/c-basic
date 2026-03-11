#include <stdio.h>

int main() {
  // Los operadores relacionales comparan dos valores y devuelven
  // 1 (verdadero) o 0 (falso). En Python devuelven True/False.

  int a = 10;
  int b = 20;

  printf("a = %d, b = %d\n\n", a, b);

  printf("a == b  -> %d\n", a == b);   // 0 (falso)
  printf("a != b  -> %d\n", a != b);   // 1 (verdadero)
  printf("a <  b  -> %d\n", a < b);    // 1
  printf("a >  b  -> %d\n", a > b);    // 0
  printf("a <= b  -> %d\n", a <= b);   // 1
  printf("a >= b  -> %d\n", a >= b);   // 0

  // TRAMPA MORTAL: = vs ==
  // En Python: if x = 5 -> SyntaxError
  // En C:      if (x = 5) -> COMPILA, asigna 5 a x y evalúa 5 (verdadero)
  printf("\n--- Cuidado con = vs == ---\n");
  int x = 0;
  printf("x antes: %d\n", x);
  // if (x = 5) asignaría 5 a x (¡no es comparación!)
  // Usa siempre == para comparar
  if (x == 5) {
    printf("x es 5\n");
  } else {
    printf("x NO es 5 (x = %d)\n", x);
  }

  return 0;
}
