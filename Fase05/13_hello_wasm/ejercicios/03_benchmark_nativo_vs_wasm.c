// RETO 03: Comparar rendimiento entre nativo y WebAssembly
//
// Tu tarea:
// 1. Compilar como nativo con optimización:
//    gcc -O2 -Wall -std=c11 03_benchmark_nativo_vs_wasm.c -o 03_nativo -lm
//    ./03_nativo
//
// 2. Compilar como Wasm con optimización:
//    emcc -O2 03_benchmark_nativo_vs_wasm.c -o 03_wasm.html -lm
//    Abrir en el navegador y ver la consola (F12)
//
// 3. Anotar los tiempos de ambos y calcular el ratio
//
// 4. Repetir con -O0 (sin optimizar) y comparar
//
// 5. Repetir con -O3 y comparar
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <math.h>
#include <time.h>

#define ITERACIONES 50000000

// Test 1: suma con operaciones de punto flotante
double benchmark_floats(int n) {
  double resultado = 0.0;
  for (int i = 1; i <= n; i++) {
    resultado += sin((double)i * 0.0001) * cos((double)i * 0.0002);
  }
  return resultado;
}

// Test 2: operaciones enteras intensivas
long benchmark_enteros(int n) {
  long resultado = 0;
  for (int i = 1; i <= n; i++) {
    resultado += (long)i * i;
    resultado ^= resultado >> 3;
    resultado += resultado << 2;
    resultado &= 0x7FFFFFFFFFFFFFFFLL;
  }
  return resultado;
}

// Test 3: acceso a memoria (array)
double benchmark_memoria(int n) {
  static int arr[10000];
  for (int i = 0; i < 10000; i++) arr[i] = i;

  long suma = 0;
  for (int iter = 0; iter < n / 10000; iter++) {
    for (int i = 0; i < 10000; i++) {
      suma += arr[i];
      arr[i] = (int)(suma & 0xFFFF);
    }
  }
  return (double)suma;
}

int main() {
  printf("=== Benchmark: nativo vs WebAssembly ===\n\n");

#ifdef __EMSCRIPTEN__
  printf("Plataforma: WebAssembly (emcc)\n");
#else
  printf("Plataforma: Nativo (gcc)\n");
#endif
  printf("Iteraciones: %d\n\n", ITERACIONES);

  // Test 1: floats
  clock_t t0 = clock();
  double r1 = benchmark_floats(ITERACIONES);
  clock_t t1 = clock();
  double tiempo1 = (double)(t1 - t0) / CLOCKS_PER_SEC;
  printf("Test floats:   %.4f seg  (resultado=%.6f)\n", tiempo1, r1);

  // Test 2: enteros
  t0 = clock();
  long r2 = benchmark_enteros(ITERACIONES);
  t1 = clock();
  double tiempo2 = (double)(t1 - t0) / CLOCKS_PER_SEC;
  printf("Test enteros:  %.4f seg  (resultado=%ld)\n", tiempo2, r2);

  // Test 3: memoria
  t0 = clock();
  double r3 = benchmark_memoria(ITERACIONES);
  t1 = clock();
  double tiempo3 = (double)(t1 - t0) / CLOCKS_PER_SEC;
  printf("Test memoria:  %.4f seg  (resultado=%.0f)\n", tiempo3, r3);

  double total = tiempo1 + tiempo2 + tiempo3;
  printf("\nTotal:         %.4f seg\n", total);

  return 0;
}

// TODO: Anota tus resultados:
//
// | Test     | gcc -O2 (seg) | emcc -O2 (seg) | Ratio Wasm/Nativo |
// |----------|--------------|----------------|-------------------|
// | Floats   |              |                |                   |
// | Enteros  |              |                |                   |
// | Memoria  |              |                |                   |
// | Total    |              |                |                   |
//
// ¿El ratio está entre 0.8 y 1.2? ___
// ¿Qué test es más lento en Wasm? ___
