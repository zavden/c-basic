#include <stdio.h>
#include <emscripten.h>

// Exportar funciones C a JavaScript con EMSCRIPTEN_KEEPALIVE.
//
// Compilar:
//   emcc 01_keepalive_basico.c -o 01.html \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1
//
// En el navegador (F12 → Console):
//   Module._sumar(3, 7)          → 10
//   Module._multiplicar(4, 5)    → 20
//   Module._factorial(10)        → 3628800

EMSCRIPTEN_KEEPALIVE
int sumar(int a, int b) {
  return a + b;
}

EMSCRIPTEN_KEEPALIVE
int multiplicar(int a, int b) {
  return a * b;
}

EMSCRIPTEN_KEEPALIVE
int factorial(int n) {
  int result = 1;
  for (int i = 2; i <= n; i++) {
    result *= i;
  }
  return result;
}

EMSCRIPTEN_KEEPALIVE
double potencia(double base, int exp) {
  double result = 1.0;
  for (int i = 0; i < exp; i++) {
    result *= base;
  }
  return result;
}

int main() {
  printf("=== EMSCRIPTEN_KEEPALIVE basico ===\n\n");
  printf("Funciones exportadas:\n");
  printf("  sumar(3, 7) = %d\n", sumar(3, 7));
  printf("  multiplicar(4, 5) = %d\n", multiplicar(4, 5));
  printf("  factorial(10) = %d\n", factorial(10));
  printf("  potencia(2.0, 10) = %.0f\n", potencia(2.0, 10));
  printf("\nAbre la consola (F12) y prueba:\n");
  printf("  Module._sumar(100, 200)\n");
  printf("  Module._factorial(12)\n");
  return 0;
}
