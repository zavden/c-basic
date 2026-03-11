#include <stdio.h>
#include <math.h>

// Funciones matemáticas en Wasm.
//
// Compilar nativo: gcc -Wall -std=c11 03_matematicas.c -o 03 -lm
// Compilar wasm:   emcc 03_matematicas.c -o 03.html -lm
//
// math.h funciona completamente en Wasm. Las funciones se compilan
// a instrucciones Wasm nativas (f64.sqrt, f64.abs, etc.) o a
// implementaciones en software incluidas por Emscripten.

int main() {
  printf("=== Matematicas en WebAssembly ===\n\n");

  double x = 2.0;
  double y = 3.0;

  printf("x = %.2f, y = %.2f\n\n", x, y);

  // Operaciones básicas
  printf("--- Basicas ---\n");
  printf("  x + y = %.2f\n", x + y);
  printf("  x * y = %.2f\n", x * y);
  printf("  x / y = %.6f\n", x / y);
  printf("  fmod(y, x) = %.2f\n", fmod(y, x));

  // Potencias y raíces
  printf("\n--- Potencias ---\n");
  printf("  pow(x, y)  = %.2f\n", pow(x, y));
  printf("  sqrt(x)    = %.6f\n", sqrt(x));
  printf("  cbrt(27.0) = %.2f\n", cbrt(27.0));

  // Trigonometría
  printf("\n--- Trigonometria ---\n");
  double pi = acos(-1.0);
  printf("  pi = %.15f\n", pi);
  printf("  sin(pi/6) = %.6f (esperado 0.5)\n", sin(pi / 6.0));
  printf("  cos(pi/3) = %.6f (esperado 0.5)\n", cos(pi / 3.0));
  printf("  tan(pi/4) = %.6f (esperado 1.0)\n", tan(pi / 4.0));

  // Logaritmos
  printf("\n--- Logaritmos ---\n");
  printf("  log(e)    = %.6f (esperado 1.0)\n", log(exp(1.0)));
  printf("  log10(100) = %.6f (esperado 2.0)\n", log10(100.0));
  printf("  log2(256)  = %.6f (esperado 8.0)\n", log2(256.0));

  // Redondeo
  printf("\n--- Redondeo ---\n");
  double val = 3.7;
  printf("  floor(%.1f) = %.1f\n", val, floor(val));
  printf("  ceil(%.1f)  = %.1f\n", val, ceil(val));
  printf("  round(%.1f) = %.1f\n", val, round(val));

  // Caso práctico: distancia entre dos puntos
  printf("\n--- Distancia 2D ---\n");
  double x1 = 1.0, y1 = 2.0;
  double x2 = 4.0, y2 = 6.0;
  double dist = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
  printf("  (%g,%g) → (%g,%g): distancia = %.4f\n", x1, y1, x2, y2, dist);

  return 0;
}
