// RETO 01: Comparar flags de optimización
//
// Tu tarea:
// 1. Compilar este archivo con 5 niveles de optimización:
//    emcc 01_comparar_flags.c -o build/01_O0.html -O0 -lm
//    emcc 01_comparar_flags.c -o build/01_O2.html -O2 -lm
//    emcc 01_comparar_flags.c -o build/01_O3.html -O3 -lm
//    emcc 01_comparar_flags.c -o build/01_Os.html -Os -lm
//    emcc 01_comparar_flags.c -o build/01_Oz.html -Oz -lm
//
// 2. Comparar tamaños:
//    ls -lh build/01_*.wasm
//    ls -lh build/01_*.js
//
// 3. Abrir cada versión en el navegador y anotar los tiempos
//
// 4. Compilar con --closure 1 y comparar el .js:
//    emcc 01_comparar_flags.c -o build/01_Os_closure.html -Os --closure 1 -lm
//    ls -lh build/01_Os.js build/01_Os_closure.js
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <math.h>
#include <time.h>

#define N 30000000

// Benchmark 1: cálculo intensivo con floats
double benchmark_floats(int n) {
  double suma = 0.0;
  for (int i = 1; i <= n; i++) {
    double x = (double)i * 0.00001;
    suma += sin(x) * cos(x * 0.5) + sqrt(x);
  }
  return suma;
}

// Benchmark 2: operaciones enteras
long long benchmark_enteros(int n) {
  long long resultado = 1;
  for (int i = 1; i <= n; i++) {
    resultado = (resultado * 31 + i) % 1000000007LL;
  }
  return resultado;
}

// Benchmark 3: acceso a array
double benchmark_array(int n) {
  static int arr[10000];
  for (int i = 0; i < 10000; i++) arr[i] = i;

  long long suma = 0;
  for (int rep = 0; rep < n / 10000; rep++) {
    for (int i = 0; i < 10000; i++) {
      suma += arr[i];
      arr[i] = (int)((suma >> 4) & 0xFFFF);
    }
  }
  return (double)suma;
}

int main() {
  printf("=== Comparar flags de optimizacion ===\n\n");
  printf("N = %d\n\n", N);

  clock_t t0, t1;

  t0 = clock();
  double r1 = benchmark_floats(N);
  t1 = clock();
  printf("Floats:   %.4f seg (res=%.4f)\n",
         (double)(t1 - t0) / CLOCKS_PER_SEC, r1);

  t0 = clock();
  long long r2 = benchmark_enteros(N);
  t1 = clock();
  printf("Enteros:  %.4f seg (res=%lld)\n",
         (double)(t1 - t0) / CLOCKS_PER_SEC, r2);

  t0 = clock();
  double r3 = benchmark_array(N);
  t1 = clock();
  printf("Array:    %.4f seg (res=%.0f)\n",
         (double)(t1 - t0) / CLOCKS_PER_SEC, r3);

  return 0;
}

// TODO: Completa esta tabla con tus resultados:
//
// | Flag | .wasm (KB) | .js (KB) | Tiempo (seg) |
// |------|-----------|---------|-------------|
// | -O0  |           |         |             |
// | -O2  |           |         |             |
// | -O3  |           |         |             |
// | -Os  |           |         |             |
// | -Oz  |           |         |             |
// | -Os --closure 1 | | |              |
//
// 1. ¿Qué flag produce el .wasm más pequeño? ___
// 2. ¿Qué flag produce el .js más pequeño? ___
// 3. ¿Qué flag da mejor rendimiento? ___
// 4. ¿Cuánto reduce --closure 1 el .js? ___
