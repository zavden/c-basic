#include <stdio.h>
#include <emscripten.h>

// Usar Module.ccall() desde JavaScript.
//
// Compilar:
//   emcc 02_ccall_basico.c -o 02.html \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1
//
// En el navegador (F12 → Console):
//   Module.ccall('sumar', 'number', ['number','number'], [3, 7])
//   Module.ccall('es_primo', 'number', ['number'], [17])
//   Module.ccall('celsius_a_fahrenheit', 'number', ['number'], [100])

EMSCRIPTEN_KEEPALIVE
int sumar(int a, int b) {
  return a + b;
}

EMSCRIPTEN_KEEPALIVE
int es_primo(int n) {
  if (n < 2) return 0;
  for (int i = 2; i * i <= n; i++) {
    if (n % i == 0) return 0;
  }
  return 1;
}

EMSCRIPTEN_KEEPALIVE
double celsius_a_fahrenheit(double celsius) {
  return celsius * 9.0 / 5.0 + 32.0;
}

EMSCRIPTEN_KEEPALIVE
int contar_primos(int hasta) {
  int count = 0;
  for (int n = 2; n <= hasta; n++) {
    if (es_primo(n)) count++;
  }
  return count;
}

int main() {
  printf("=== Module.ccall() ===\n\n");
  printf("Prueba en consola (F12):\n\n");
  printf("  Module.ccall('sumar', 'number', ['number','number'], [3, 7])\n");
  printf("  → 10\n\n");
  printf("  Module.ccall('es_primo', 'number', ['number'], [17])\n");
  printf("  → 1 (true)\n\n");
  printf("  Module.ccall('celsius_a_fahrenheit', 'number', ['number'], [100])\n");
  printf("  → 212\n\n");
  printf("  Module.ccall('contar_primos', 'number', ['number'], [1000])\n");
  printf("  → 168\n");
  return 0;
}
