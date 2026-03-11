#include <stdio.h>
#include <math.h>
#include <time.h>

// Comparar niveles de optimización -O0, -O2, -O3, -Os, -Oz.
//
// Compilar con cada nivel:
//   emcc 01_comparar_niveles.c -o build/01_O0.html -O0 -lm
//   emcc 01_comparar_niveles.c -o build/01_O2.html -O2 -lm
//   emcc 01_comparar_niveles.c -o build/01_O3.html -O3 -lm
//   emcc 01_comparar_niveles.c -o build/01_Os.html -Os -lm
//   emcc 01_comparar_niveles.c -o build/01_Oz.html -Oz -lm
//
// Comparar tamaños:
//   ls -lh build/01_*.wasm
//
// Abrir cada uno en el navegador y comparar tiempos.

#define N 20000000

double benchmark_trig(int n) {
  double suma = 0.0;
  for (int i = 0; i < n; i++) {
    double x = (double)i * 0.0001;
    suma += sin(x) * cos(x) + tan(x * 0.5);
  }
  return suma;
}

double benchmark_arith(int n) {
  double suma = 0.0;
  for (int i = 1; i <= n; i++) {
    suma += (double)i / (double)(i + 1);
    suma -= (double)i / (double)(i + 2);
  }
  return suma;
}

int main() {
  printf("=== Comparar niveles de optimizacion ===\n\n");

#ifdef __EMSCRIPTEN__
  printf("Compilado con: emcc\n");
#else
  printf("Compilado con: gcc nativo\n");
#endif
  printf("Iteraciones: %d\n\n", N);

  clock_t t0, t1;

  t0 = clock();
  double r1 = benchmark_trig(N);
  t1 = clock();
  double tiempo1 = (double)(t1 - t0) / CLOCKS_PER_SEC;
  printf("Trigonometria: %.4f seg (resultado=%.6f)\n", tiempo1, r1);

  t0 = clock();
  double r2 = benchmark_arith(N);
  t1 = clock();
  double tiempo2 = (double)(t1 - t0) / CLOCKS_PER_SEC;
  printf("Aritmetica:    %.4f seg (resultado=%.6f)\n", tiempo2, r2);

  printf("\nTotal: %.4f seg\n\n", tiempo1 + tiempo2);

  printf("Compara estos tiempos y los tamaños .wasm:\n");
  printf("  ls -lh build/01_*.wasm\n");

  return 0;
}
