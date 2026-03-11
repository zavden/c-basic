#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <emscripten.h>

// Compilación óptima para producción: todos los flags juntos.
//
// Desarrollo (debug):
//   emcc 12_produccion_optima.c -o build/12_dev.html \
//     -O0 -g4 -s ASSERTIONS=1 -lm
//
// Producción (velocidad):
//   emcc 12_produccion_optima.c -o build/12_prod.html \
//     -O2 --closure 1 -s NO_FILESYSTEM=1 -s ASSERTIONS=0 \
//     -s EXPORTED_FUNCTIONS="['_main','_procesar_datos','_obtener_resultado']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall']" -lm
//
// Producción (tamaño mínimo):
//   emcc 12_produccion_optima.c -o build/12_tiny.html \
//     -Oz --closure 1 -s NO_FILESYSTEM=1 -s ASSERTIONS=0 \
//     -s EXPORTED_FUNCTIONS="['_main','_procesar_datos','_obtener_resultado']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall']" -lm
//
// Comparar:
//   ls -lh build/12_dev.wasm build/12_prod.wasm build/12_tiny.wasm
//   ls -lh build/12_dev.js build/12_prod.js build/12_tiny.js

#define MAX_DATOS 1000

static double resultados[MAX_DATOS];
static int n_resultados = 0;

EMSCRIPTEN_KEEPALIVE
int procesar_datos(double *entrada, int n) {
  if (n > MAX_DATOS) n = MAX_DATOS;
  n_resultados = n;

  // Normalizar datos al rango [0, 1]
  double min = entrada[0], max = entrada[0];
  for (int i = 1; i < n; i++) {
    if (entrada[i] < min) min = entrada[i];
    if (entrada[i] > max) max = entrada[i];
  }

  double rango = max - min;
  if (rango < 1e-10) rango = 1.0;

  for (int i = 0; i < n; i++) {
    resultados[i] = (entrada[i] - min) / rango;
  }

  // Calcular estadísticas
  double suma = 0, suma_sq = 0;
  for (int i = 0; i < n; i++) {
    suma += resultados[i];
    suma_sq += resultados[i] * resultados[i];
  }

  double media = suma / n;
  double varianza = suma_sq / n - media * media;

  printf("Procesados %d datos: media=%.4f, stddev=%.4f\n",
         n, media, sqrt(varianza));

  return 0;
}

EMSCRIPTEN_KEEPALIVE
double* obtener_resultado() {
  return resultados;
}

int main() {
  printf("=== Compilacion optima para produccion ===\n\n");

  // Datos de prueba
  double datos[] = {23, 45, 12, 67, 89, 34, 56, 78, 90, 11};
  int n = 10;

  procesar_datos(datos, n);

  printf("\nDatos normalizados:\n");
  for (int i = 0; i < n; i++) {
    printf("  [%d] %.2f → %.4f\n", i, datos[i], resultados[i]);
  }

  printf("\n--- Flags de produccion ---\n");
  printf("  -Os o -O2          → optimizar wasm\n");
  printf("  --closure 1        → minificar JS\n");
  printf("  -s NO_FILESYSTEM=1 → sin FS virtual\n");
  printf("  -s ASSERTIONS=0    → sin verificaciones\n");
  printf("  EXPORTED_FUNCTIONS → solo lo necesario\n");

  return 0;
}
