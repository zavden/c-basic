#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <emscripten.h>

// Patrón completo: enviar array JS → C, procesar, retornar resultado.
//
// Compilar:
//   emcc 14_array_bidireccional.c -o 14.html \
//     -s EXPORTED_FUNCTIONS="['_main','_malloc','_free','_procesar_señal','_obtener_resultado','_obtener_n_resultado']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1 -lm

static float *resultado_global = NULL;
static int resultado_n = 0;

// Procesar una "señal": aplicar filtro paso-bajo simple
EMSCRIPTEN_KEEPALIVE
int procesar_señal(float *entrada, int n, float alpha) {
  if (resultado_global != NULL) free(resultado_global);

  resultado_global = malloc((size_t)n * sizeof(float));
  if (resultado_global == NULL) return -1;
  resultado_n = n;

  // Filtro exponencial: y[i] = alpha * x[i] + (1-alpha) * y[i-1]
  resultado_global[0] = entrada[0];
  for (int i = 1; i < n; i++) {
    resultado_global[i] = alpha * entrada[i] + (1.0f - alpha) * resultado_global[i - 1];
  }

  printf("Señal procesada: %d muestras, alpha=%.2f\n", n, alpha);
  return 0;
}

EMSCRIPTEN_KEEPALIVE
float* obtener_resultado() {
  return resultado_global;
}

EMSCRIPTEN_KEEPALIVE
int obtener_n_resultado() {
  return resultado_n;
}

// Calcular RMS (Root Mean Square) de una señal
EMSCRIPTEN_KEEPALIVE
float calcular_rms(float *datos, int n) {
  float suma = 0;
  for (int i = 0; i < n; i++) {
    suma += datos[i] * datos[i];
  }
  return sqrtf(suma / (float)n);
}

int main() {
  printf("=== Array bidireccional: JS ↔ C ===\n\n");

  printf("Patron completo en JavaScript:\n\n");

  printf("// 1. Generar señal ruidosa en JS\n");
  printf("const N = 100;\n");
  printf("const señal = new Float32Array(N);\n");
  printf("for (let i=0; i<N; i++)\n");
  printf("  señal[i] = Math.sin(i*0.1) + (Math.random()-0.5)*0.5;\n\n");

  printf("// 2. Enviar a C\n");
  printf("const ptrIn = Module._malloc(N * 4);\n");
  printf("Module.HEAPF32.set(señal, ptrIn >> 2);\n\n");

  printf("// 3. Procesar en C (filtro paso-bajo)\n");
  printf("Module._procesar_señal(ptrIn, N, 0.1);\n\n");

  printf("// 4. Leer resultado de vuelta en JS\n");
  printf("const ptrOut = Module._obtener_resultado();\n");
  printf("const nOut = Module._obtener_n_resultado();\n");
  printf("const filtrada = new Float32Array(nOut);\n");
  printf("for (let i=0; i<nOut; i++)\n");
  printf("  filtrada[i] = Module.HEAPF32[(ptrOut>>2)+i];\n\n");

  printf("// 5. Liberar entrada (resultado se libera internamente)\n");
  printf("Module._free(ptrIn);\n\n");

  printf("// 6. Usar resultado en JS\n");
  printf("console.log('Señal filtrada:', filtrada);\n");

  return 0;
}
