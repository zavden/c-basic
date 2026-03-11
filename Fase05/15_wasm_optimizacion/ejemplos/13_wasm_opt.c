#include <stdio.h>
#include <math.h>

// Usar wasm-opt (binaryen) para optimizar un .wasm existente.
//
// Compilar sin mucha optimización:
//   emcc 13_wasm_opt.c -o build/13.html -O1 -lm
//
// Luego optimizar con wasm-opt:
//   wasm-opt -Os build/13.wasm -o build/13_opt.wasm
//
// Comparar tamaños:
//   ls -lh build/13.wasm build/13_opt.wasm
//
// wasm-opt es útil cuando:
//   - Recibes un .wasm de terceros sin fuentes
//   - Quieres una segunda pasada de optimización
//   - Necesitas transformaciones específicas (ej: asyncify)
//
// Instalar binaryen:
//   sudo apt install binaryen

#define N 1000

void generar_tabla_senos(int n) {
  printf("--- Tabla de senos ---\n");
  double pi = acos(-1.0);
  printf("  %6s  %12s  %12s\n", "Grados", "sin(x)", "cos(x)");
  printf("  %6s  %12s  %12s\n", "------", "--------", "--------");

  for (int i = 0; i <= n; i += n / 12) {
    double rad = (double)i * pi / 180.0;
    printf("  %5d°  %+12.8f  %+12.8f\n", i, sin(rad), cos(rad));
  }
}

double integral_simpson(double (*f)(double), double a, double b, int n) {
  if (n % 2 != 0) n++;
  double h = (b - a) / n;
  double suma = f(a) + f(b);

  for (int i = 1; i < n; i++) {
    double x = a + i * h;
    suma += (i % 2 == 0) ? 2.0 * f(x) : 4.0 * f(x);
  }

  return suma * h / 3.0;
}

double mi_funcion(double x) {
  return sin(x) * sin(x);
}

int main() {
  printf("=== wasm-opt: optimizar .wasm post-compilacion ===\n\n");

  generar_tabla_senos(360);

  printf("\n--- Integral numerica (Simpson) ---\n");
  double pi = acos(-1.0);
  double resultado = integral_simpson(mi_funcion, 0, pi, N);
  printf("  Integral de sin²(x) de 0 a pi = %.10f\n", resultado);
  printf("  Valor exacto: pi/2 = %.10f\n", pi / 2.0);
  printf("  Error: %.2e\n\n", fabs(resultado - pi / 2.0));

  printf("--- Comandos ---\n");
  printf("  wasm-opt -Os build/13.wasm -o build/13_opt.wasm\n");
  printf("  wasm-opt -O3 build/13.wasm -o build/13_fast.wasm\n");
  printf("  ls -lh build/13*.wasm\n");

  return 0;
}
