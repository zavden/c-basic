#include <stdio.h>
#include <math.h>
#include <emscripten.h>

// Controlar qué funciones se exportan para reducir tamaño.
//
// Exportar TODO (más grande):
//   emcc 07_exported_functions.c -o build/07_todo.html -Os -lm
//
// Exportar solo lo necesario (más pequeño):
//   emcc 07_exported_functions.c -o build/07_min.html -Os -lm \
//     -s EXPORTED_FUNCTIONS="['_main','_sumar','_distancia']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall']"
//
// Comparar:
//   ls -lh build/07_todo.wasm build/07_min.wasm
//
// Con EXPORTED_FUNCTIONS explícito, el dead code eliminator puede
// remover funciones que nadie llama.

EMSCRIPTEN_KEEPALIVE
int sumar(int a, int b) {
  return a + b;
}

EMSCRIPTEN_KEEPALIVE
int restar(int a, int b) {
  return a - b;
}

EMSCRIPTEN_KEEPALIVE
double distancia(double x1, double y1, double x2, double y2) {
  double dx = x2 - x1, dy = y2 - y1;
  return sqrt(dx * dx + dy * dy);
}

// Estas funciones son grandes pero quizás no las necesitas
EMSCRIPTEN_KEEPALIVE
double calcular_serie(int n) {
  double suma = 0;
  for (int i = 1; i <= n; i++) {
    suma += sin((double)i) / (double)i;
  }
  return suma;
}

EMSCRIPTEN_KEEPALIVE
int contar_primos(int hasta) {
  int count = 0;
  for (int n = 2; n <= hasta; n++) {
    int primo = 1;
    for (int i = 2; i * i <= n; i++) {
      if (n % i == 0) { primo = 0; break; }
    }
    if (primo) count++;
  }
  return count;
}

int main() {
  printf("=== EXPORTED_FUNCTIONS: control de exports ===\n\n");

  printf("Funciones disponibles:\n");
  printf("  sumar(3, 7) = %d\n", sumar(3, 7));
  printf("  restar(10, 3) = %d\n", restar(10, 3));
  printf("  distancia(0,0,3,4) = %.1f\n", distancia(0, 0, 3, 4));
  printf("  calcular_serie(1000) = %.6f\n", calcular_serie(1000));
  printf("  contar_primos(100) = %d\n\n", contar_primos(100));

  printf("Si solo necesitas sumar y distancia, exporta solo esas:\n");
  printf("  -s EXPORTED_FUNCTIONS=\"['_main','_sumar','_distancia']\"\n");
  printf("El .wasm sera mas pequeno porque el linker elimina\n");
  printf("las funciones no referenciadas.\n");

  return 0;
}
