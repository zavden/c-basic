#include <stdio.h>
#include <time.h>

// Medir rendimiento de un cálculo en Wasm vs nativo.
//
// Compilar nativo:  gcc -O2 -Wall -std=c11 04_bucles_rendimiento.c -o 04
// Compilar wasm:    emcc -O2 04_bucles_rendimiento.c -o 04.html
//
// Comparar los tiempos de ejecución entre nativo y navegador.
// Wasm debería ser ~80-95% del rendimiento nativo.
//
// NOTA: clock() funciona en Wasm gracias a Emscripten,
// pero la precisión puede variar entre navegadores.

#define ITERACIONES 100000000

// Suma de serie armónica: 1/1 + 1/2 + 1/3 + ... + 1/N
double serie_armonica(int n) {
  double suma = 0.0;
  for (int i = 1; i <= n; i++) {
    suma += 1.0 / (double)i;
  }
  return suma;
}

// Calcular pi con la serie de Leibniz: pi/4 = 1 - 1/3 + 1/5 - 1/7 + ...
double leibniz_pi(int iteraciones) {
  double suma = 0.0;
  for (int i = 0; i < iteraciones; i++) {
    double termino = 1.0 / (2.0 * i + 1.0);
    if (i % 2 == 0)
      suma += termino;
    else
      suma -= termino;
  }
  return suma * 4.0;
}

int main() {
  printf("=== Rendimiento en WebAssembly ===\n\n");
  printf("Iteraciones: %d\n\n", ITERACIONES);

  // Test 1: Serie armónica
  clock_t inicio = clock();
  double resultado1 = serie_armonica(ITERACIONES);
  clock_t fin = clock();
  double tiempo1 = (double)(fin - inicio) / CLOCKS_PER_SEC;

  printf("Serie armonica:\n");
  printf("  H(%d) = %.10f\n", ITERACIONES, resultado1);
  printf("  Tiempo: %.4f segundos\n\n", tiempo1);

  // Test 2: Pi con Leibniz
  inicio = clock();
  double resultado2 = leibniz_pi(ITERACIONES);
  fin = clock();
  double tiempo2 = (double)(fin - inicio) / CLOCKS_PER_SEC;

  printf("Pi (Leibniz, %d terminos):\n", ITERACIONES);
  printf("  pi ≈ %.15f\n", resultado2);
  printf("  Tiempo: %.4f segundos\n\n", tiempo2);

  printf("Compara estos tiempos entre:\n");
  printf("  - gcc -O2 (nativo)\n");
  printf("  - emcc -O2 (Wasm en navegador)\n");
  printf("Wasm deberia estar dentro del 80-95%% del nativo.\n");

  return 0;
}
