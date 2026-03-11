#include <stdio.h>
#include <limits.h>

// Undefined behavior: overflow de enteros con signo.
// Verificar con:
//   gcc -g -O0 -fsanitize=undefined -std=c11 09_ubsan_integer_overflow.c -o 09
//   ./09
//
// UBSan reportará:
//   runtime error: signed integer overflow

int main() {
  printf("=== UBSan: integer overflow ===\n\n");

  // INT_MAX = 2147483647 para int de 32 bits
  printf("INT_MAX = %d\n", INT_MAX);
  printf("INT_MIN = %d\n\n", INT_MIN);

  // BUG 1: overflow por suma
  int a = INT_MAX;
  int b = a + 1;  // Undefined behavior!
  printf("INT_MAX + 1 = %d (UB! parece negativo por wrap-around)\n", b);

  // BUG 2: overflow por multiplicación
  int x = 100000;
  int y = x * x;  // 10^10 no cabe en int (max ~2*10^9)
  printf("100000 * 100000 = %d (UB! overflow)\n", y);

  // BUG 3: negación de INT_MIN
  int c = INT_MIN;
  int d = -c;  // UB: -INT_MIN no cabe en int
  printf("-INT_MIN = %d (UB!)\n", d);

  // VERSIÓN SEGURA: verificar antes de operar
  printf("\n--- Verificacion segura ---\n");
  if (a <= INT_MAX - 1) {
    printf("INT_MAX - 1 + 1 = %d (seguro)\n", (INT_MAX - 1) + 1);
  } else {
    printf("No se puede sumar 1 a INT_MAX sin overflow\n");
  }

  // Usar long para rangos más grandes
  long xl = 100000L;
  long yl = xl * xl;
  printf("100000L * 100000L = %ld (cabe en long)\n", yl);

  return 0;
}

// UBSan detecta estos errores en tiempo de ejecución.
// Sin UBSan, el compilador ASUME que nunca hay overflow
// y puede optimizar de formas inesperadas.
