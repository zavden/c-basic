#include <stdio.h>
#include <math.h>

// Demostrar --closure 1 para reducir el glue code JS.
//
// Sin closure:
//   emcc 02_closure_compiler.c -o build/02_sin.html -Os -lm
//   ls -lh build/02_sin.js
//
// Con closure:
//   emcc 02_closure_compiler.c -o build/02_con.html -Os --closure 1 -lm
//   ls -lh build/02_con.js
//
// Comparar tamaños del .js (el .wasm será similar).
// El .js con --closure 1 debería ser 40-60% más pequeño.

double calcular_pi_bbp(int iteraciones) {
  // Fórmula BBP (Bailey-Borwein-Plouffe) para pi
  double pi = 0.0;
  for (int k = 0; k < iteraciones; k++) {
    double dk = (double)k;
    double term = 1.0 / pow(16.0, dk) * (
      4.0 / (8.0 * dk + 1.0) -
      2.0 / (8.0 * dk + 4.0) -
      1.0 / (8.0 * dk + 5.0) -
      1.0 / (8.0 * dk + 6.0)
    );
    pi += term;
  }
  return pi;
}

double calcular_e_taylor(int terminos) {
  double e = 0.0;
  double factorial = 1.0;
  for (int i = 0; i < terminos; i++) {
    if (i > 0) factorial *= i;
    e += 1.0 / factorial;
  }
  return e;
}

int main() {
  printf("=== --closure 1: reducir glue code ===\n\n");

  printf("Pi  (BBP, 20 terminos) = %.15f\n", calcular_pi_bbp(20));
  printf("Pi  (referencia)       = 3.141592653589793\n\n");

  printf("e   (Taylor, 20 terminos) = %.15f\n", calcular_e_taylor(20));
  printf("e   (referencia)          = 2.718281828459045\n\n");

  printf("--- Compara tamaños ---\n");
  printf("  Sin --closure 1:\n");
  printf("    emcc ... -Os -o sin.html\n");
  printf("    ls -lh sin.js\n\n");
  printf("  Con --closure 1:\n");
  printf("    emcc ... -Os --closure 1 -o con.html\n");
  printf("    ls -lh con.js\n\n");
  printf("El .js con closure deberia ser ~50%% mas pequeno.\n");

  return 0;
}
