#include <stdio.h>
#include <math.h>
#include <emscripten.h>

// Usar Module.cwrap() para crear wrappers reutilizables.
//
// Compilar:
//   emcc 03_cwrap_wrapper.c -o 03.html \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1 -lm
//
// En el navegador (F12 → Console):
//   const dist = Module.cwrap('distancia_2d', 'number',
//     ['number','number','number','number']);
//   dist(0, 0, 3, 4)  → 5
//   dist(1, 1, 4, 5)  → 5

EMSCRIPTEN_KEEPALIVE
double distancia_2d(double x1, double y1, double x2, double y2) {
  double dx = x2 - x1;
  double dy = y2 - y1;
  return sqrt(dx * dx + dy * dy);
}

EMSCRIPTEN_KEEPALIVE
double area_circulo(double radio) {
  return acos(-1.0) * radio * radio;
}

EMSCRIPTEN_KEEPALIVE
double hipotenusa(double a, double b) {
  return sqrt(a * a + b * b);
}

EMSCRIPTEN_KEEPALIVE
int fibonacci(int n) {
  if (n <= 0) return 0;
  if (n == 1) return 1;
  int a = 0, b = 1;
  for (int i = 2; i <= n; i++) {
    int temp = a + b;
    a = b;
    b = temp;
  }
  return b;
}

int main() {
  printf("=== Module.cwrap() ===\n\n");
  printf("cwrap crea un wrapper JS reutilizable:\n\n");
  printf("  const dist = Module.cwrap('distancia_2d', 'number',\n");
  printf("    ['number','number','number','number']);\n\n");
  printf("  dist(0, 0, 3, 4)  → %.1f\n", distancia_2d(0, 0, 3, 4));
  printf("  dist(1, 1, 4, 5)  → %.1f\n\n", distancia_2d(1, 1, 4, 5));

  printf("  const area = Module.cwrap('area_circulo', 'number', ['number']);\n");
  printf("  area(1)   → %.6f\n", area_circulo(1));
  printf("  area(10)  → %.2f\n\n", area_circulo(10));

  printf("  const fib = Module.cwrap('fibonacci', 'number', ['number']);\n");
  printf("  for (let i=0; i<=10; i++) console.log(fib(i));\n");
  return 0;
}
