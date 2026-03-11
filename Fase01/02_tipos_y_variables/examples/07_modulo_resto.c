#include <stdio.h>

int main() {
  // El operador % devuelve el RESTO de la división entera.
  // Solo funciona con enteros (int, long, etc.), NO con float/double.

  printf("=== Operador Modulo (%%) ===\n\n");

  printf("10 %% 3 = %d (10 = 3*3 + 1, sobra 1)\n", 10 % 3);
  printf("10 %% 5 = %d (10 = 5*2 + 0, sobra 0 -> divisible)\n", 10 % 5);
  printf("10 %% 7 = %d (10 = 7*1 + 3, sobra 3)\n", 10 % 7);

  // Uso práctico: saber si un número es par o impar
  printf("\n--- ¿Par o impar? ---\n");
  int numero = 17;
  int resto = numero % 2;
  printf("%d %% 2 = %d", numero, resto);
  if (resto == 0) {
    printf(" -> PAR\n");
  } else {
    printf(" -> IMPAR\n");
  }

  // Uso práctico: ciclar valores (ej. 0, 1, 2, 0, 1, 2, ...)
  printf("\n--- Ciclar con modulo ---\n");
  for (int i = 0; i < 10; i++) {
    printf("i=%d -> i%%3 = %d\n", i, i % 3);
  }

  return 0;
}
