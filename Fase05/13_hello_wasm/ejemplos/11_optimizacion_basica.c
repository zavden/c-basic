#include <stdio.h>
#include <math.h>
#include <time.h>

// Comparar niveles de optimización de emcc.
//
// Compilar con distintos niveles:
//   emcc 11_optimizacion_basica.c -o 11_O0.html -O0     # Sin optimizar (debug)
//   emcc 11_optimizacion_basica.c -o 11_O2.html -O2     # Optimización balanceada
//   emcc 11_optimizacion_basica.c -o 11_Os.html -Os     # Optimizar tamaño
//   emcc 11_optimizacion_basica.c -o 11_Oz.html -Oz     # Tamaño mínimo
//
// Comparar:
//   ls -lh 11_O0.wasm 11_O2.wasm 11_Os.wasm 11_Oz.wasm
//   → Verás la diferencia de tamaño
//
// También comparar tiempos de ejecución entre -O0 y -O2.

#define N 10000000

double calcular_mandelbrot_escape(double cx, double cy, int max_iter) {
  double zx = 0.0, zy = 0.0;
  int iter = 0;
  while (zx * zx + zy * zy < 4.0 && iter < max_iter) {
    double temp = zx * zx - zy * zy + cx;
    zy = 2.0 * zx * zy + cy;
    zx = temp;
    iter++;
  }
  return (double)iter / max_iter;
}

int main() {
  printf("=== Niveles de optimizacion ===\n\n");

  // Benchmark: calcular puntos del conjunto de Mandelbrot
  printf("Calculando %d puntos del conjunto de Mandelbrot...\n\n", N);

  clock_t inicio = clock();

  double suma = 0.0;
  for (int i = 0; i < N; i++) {
    double cx = -2.0 + 3.0 * ((double)i / N);
    double cy = -1.0 + 2.0 * ((double)(i % 1000) / 1000.0);
    suma += calcular_mandelbrot_escape(cx, cy, 100);
  }

  clock_t fin = clock();
  double tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;

  printf("Resultado: suma = %.6f\n", suma);
  printf("Tiempo:    %.4f segundos\n\n", tiempo);

  printf("Compila este mismo archivo con distintos flags:\n");
  printf("  -O0  → Sin optimizar (mas lento, mas grande)\n");
  printf("  -O2  → Optimizado (mas rapido)\n");
  printf("  -O3  → Maximo rendimiento\n");
  printf("  -Os  → Tamaño reducido\n");
  printf("  -Oz  → Tamaño minimo\n\n");

  printf("Compara tamaños con:\n");
  printf("  ls -lh *.wasm\n");

  return 0;
}
