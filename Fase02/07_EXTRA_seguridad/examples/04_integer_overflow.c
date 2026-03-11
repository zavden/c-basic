#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>

int main() {
  // Los enteros en C tienen rango fijo.
  // Desbordarlos causa comportamiento indefinido (signed)
  // o wrapping silencioso (unsigned).

  printf("=== Integer Overflow ===\n\n");

  // Rangos de tipos
  printf("--- Rangos ---\n");
  printf("  int:       %d a %d\n", INT_MIN, INT_MAX);
  printf("  unsigned:  0 a %u\n", UINT_MAX);
  printf("  size_t:    0 a %zu\n", SIZE_MAX);

  // Overflow de signed int (COMPORTAMIENTO INDEFINIDO)
  printf("\n--- Signed overflow (UB) ---\n");
  int max = INT_MAX;
  printf("  INT_MAX = %d\n", max);
  printf("  INT_MAX + 1 = COMPORTAMIENTO INDEFINIDO\n");
  printf("  (El compilador puede asumir que nunca ocurre y optimizar)\n");

  // Overflow de unsigned (wrapping definido)
  printf("\n--- Unsigned overflow (definido: wrapping) ---\n");
  unsigned int umax = UINT_MAX;
  printf("  UINT_MAX     = %u\n", umax);
  printf("  UINT_MAX + 1 = %u (vuelve a 0)\n", umax + 1);

  unsigned int uzero = 0;
  printf("  0u - 1       = %u (vuelve al maximo)\n", uzero - 1);

  // Peligro en cálculo de tamaño de malloc
  printf("\n--- Peligro: calculo de tamano para malloc ---\n");
  int n = 1073741824;  // 2^30
  printf("  n = %d\n", n);
  printf("  n * sizeof(int) = %d * 4 = %lld\n", n, (long long)n * 4);

  // Con int, se desborda:
  int size_malo = n * (int)sizeof(int);  // Overflow si int es 32 bits
  printf("  Como int:   n * 4 = %d (OVERFLOW!)\n", size_malo);

  // Con size_t, no se desborda:
  size_t size_bueno = (size_t)n * sizeof(int);
  printf("  Como size_t: n * 4 = %zu (correcto)\n", size_bueno);

  // Verificación ANTES de la operación
  printf("\n--- Verificar antes de operar ---\n");

  int a = 2000000000;
  int b = 1000000000;

  // Verificar suma
  if (b > 0 && a > INT_MAX - b) {
    printf("  %d + %d desbordaria! No ejecutamos.\n", a, b);
  } else {
    printf("  %d + %d = %d (seguro)\n", a, b, a + b);
  }

  // Verificar multiplicación
  a = 100000;
  b = 100000;
  if (a != 0 && b > INT_MAX / a) {
    printf("  %d * %d desbordaria! No ejecutamos.\n", a, b);
  } else {
    printf("  %d * %d = %d (seguro)\n", a, b, a * b);
  }

  // Conversión signed/unsigned peligrosa
  printf("\n--- Mezclar signed y unsigned ---\n");
  int negativo = -1;
  unsigned int positivo = 1;

  if (negativo < (int)positivo) {
    printf("  -1 < 1 con cast a int: TRUE (correcto)\n");
  }
  // Sin cast: -1 se convierte a unsigned → 4294967295
  // 4294967295 > 1 → FALSE (incorrecto!)
  printf("  Sin cast: -1 como unsigned = %u (PELIGROSO)\n",
         (unsigned int)negativo);

  printf("\n=== Prevencion ===\n");
  printf("1. Usa size_t para tamanos y calculos de malloc.\n");
  printf("2. Verifica overflow ANTES de la operacion.\n");
  printf("3. Usa -Wconversion -Wsign-conversion al compilar.\n");
  printf("4. Usa -fsanitize=undefined para detectar en runtime.\n");

  return 0;
}
