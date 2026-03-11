#include <stdio.h>

// Undefined behavior: división por cero y shift fuera de rango.
// Verificar con:
//   gcc -g -O0 -fsanitize=undefined -std=c11 10_ubsan_division_cero.c -o 10
//   ./10
//
// UBSan reportará:
//   runtime error: division by zero
//   runtime error: shift exponent is negative or >= width of type

int dividir(int a, int b) {
  return a / b;  // UB si b == 0
}

int main() {
  printf("=== UBSan: division por cero y shifts ===\n\n");

  // 1. División por cero
  printf("--- Division por cero ---\n");
  int resultado = dividir(10, 2);
  printf("10 / 2 = %d (OK)\n", resultado);

  // BUG: división por cero
  // resultado = dividir(10, 0);  // DESCOMENTAR: UB, crash o resultado basura
  // printf("10 / 0 = %d\n", resultado);

  // Versión segura
  int divisor = 0;
  if (divisor != 0) {
    printf("10 / %d = %d\n", divisor, 10 / divisor);
  } else {
    printf("Division por cero evitada!\n");
  }

  // 2. Shift fuera de rango
  printf("\n--- Shifts peligrosos ---\n");
  int x = 1;

  // OK: shift válido
  int ok = x << 4;  // 1 << 4 = 16
  printf("1 << 4 = %d (OK)\n", ok);

  // BUG: shift >= ancho del tipo (32 para int)
  // int mal1 = x << 32;  // DESCOMENTAR: UB
  // printf("1 << 32 = %d\n", mal1);

  // BUG: shift negativo
  // int mal2 = x << -1;  // DESCOMENTAR: UB
  // printf("1 << -1 = %d\n", mal2);

  // BUG: shift de valor negativo (implementation-defined, no UB estricto)
  int neg = -1;
  int shifted = neg << 1;  // Comportamiento definido por implementación
  printf("-1 << 1 = %d (implementation-defined)\n", shifted);

  // 3. Módulo por cero
  printf("\n--- Modulo por cero ---\n");
  // int mod = 10 % 0;  // DESCOMENTAR: UB, igual que división por cero

  printf("\nUBSan detecta estos errores en tiempo de ejecución.\n");
  printf("Sin UBSan, el programa puede crashear o dar basura.\n");

  return 0;
}
