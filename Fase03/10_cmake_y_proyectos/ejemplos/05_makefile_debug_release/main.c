#include <stdio.h>
#include <assert.h>

// Este programa se comporta diferente según DEBUG esté definido o no.
// Compilar con: make DEBUG=1 (debug) o make (release)

int factorial(int n) {
  assert(n >= 0);  // Solo funciona si NDEBUG no está definido
  if (n <= 1) return 1;
  return n * factorial(n - 1);
}

int main() {
#ifdef DEBUG
  printf("=== MODO DEBUG ===\n");
  printf("  Assertions activas, optimizacion desactivada.\n");
  printf("  Util para desarrollo y testing.\n\n");
#else
  printf("=== MODO RELEASE ===\n");
  printf("  Optimizado, sin debug info.\n");
  printf("  Util para distribucion.\n\n");
#endif

  printf("factorial(5) = %d\n", factorial(5));
  printf("factorial(10) = %d\n", factorial(10));

  // En debug, esto dispararía el assert:
  // factorial(-1);

  printf("\nsizeof(int) = %zu\n", sizeof(int));

  return 0;
}
