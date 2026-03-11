#include <stdio.h>
#include <math.h>
#include <emscripten.h>

// Compilar como módulo con MODULARIZE.
//
// Compilar:
//   emcc 13_modularize.c -o 13_lib.js \
//     -s MODULARIZE=1 \
//     -s EXPORT_NAME="createMathLib" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1 -lm
//
// Luego crear un HTML que lo use (ver 13_modularize.html):
//   <script src="13_lib.js"></script>
//   <script>
//     createMathLib().then(function(Module) {
//       console.log(Module._sumar(3, 7));
//     });
//   </script>

EMSCRIPTEN_KEEPALIVE
int sumar(int a, int b) {
  return a + b;
}

EMSCRIPTEN_KEEPALIVE
double seno(double x) {
  return sin(x);
}

EMSCRIPTEN_KEEPALIVE
double coseno(double x) {
  return cos(x);
}

EMSCRIPTEN_KEEPALIVE
double raiz(double x) {
  return sqrt(x);
}

EMSCRIPTEN_KEEPALIVE
double distancia(double x1, double y1, double x2, double y2) {
  double dx = x2 - x1, dy = y2 - y1;
  return sqrt(dx * dx + dy * dy);
}

EMSCRIPTEN_KEEPALIVE
int es_primo(int n) {
  if (n < 2) return 0;
  for (int i = 2; i * i <= n; i++) {
    if (n % i == 0) return 0;
  }
  return 1;
}

int main() {
  printf("Modulo matematico cargado.\n");
  printf("Funciones: sumar, seno, coseno, raiz, distancia, es_primo\n");
  return 0;
}
