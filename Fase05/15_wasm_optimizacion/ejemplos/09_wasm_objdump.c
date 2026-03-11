#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <emscripten.h>

// Inspeccionar el .wasm con wasm-objdump.
//
// Compilar:
//   emcc 09_wasm_objdump.c -o build/09.html -Os -lm \
//     -s EXPORTED_RUNTIME_METHODS="['ccall']" -s NO_EXIT_RUNTIME=1
//
// Inspeccionar:
//   wasm-objdump -h build/09.wasm                    # Secciones
//   wasm-objdump -x build/09.wasm | grep Export      # Exports
//   wasm-objdump -x build/09.wasm | grep Import      # Imports
//   wasm-objdump -d build/09.wasm | head -80         # Desensamblar
//
// Convertir a texto legible:
//   wasm2wat build/09.wasm -o build/09.wat
//   cat build/09.wat | head -50

EMSCRIPTEN_KEEPALIVE
int mcd(int a, int b) {
  while (b != 0) {
    int temp = b;
    b = a % b;
    a = temp;
  }
  return a;
}

EMSCRIPTEN_KEEPALIVE
int mcm(int a, int b) {
  return (a / mcd(a, b)) * b;
}

EMSCRIPTEN_KEEPALIVE
int es_perfecto(int n) {
  if (n <= 1) return 0;
  int suma = 1;
  for (int i = 2; i * i <= n; i++) {
    if (n % i == 0) {
      suma += i;
      if (i != n / i) suma += n / i;
    }
  }
  return suma == n;
}

EMSCRIPTEN_KEEPALIVE
double golden_ratio(int iteraciones) {
  double phi = 1.0;
  for (int i = 0; i < iteraciones; i++) {
    phi = 1.0 + 1.0 / phi;
  }
  return phi;
}

int main() {
  printf("=== Inspeccionar .wasm con wasm-objdump ===\n\n");

  printf("Funciones exportadas:\n");
  printf("  mcd(12, 18) = %d\n", mcd(12, 18));
  printf("  mcm(12, 18) = %d\n", mcm(12, 18));
  printf("  es_perfecto(28) = %d\n", es_perfecto(28));
  printf("  golden_ratio(50) = %.15f\n\n", golden_ratio(50));

  printf("Numeros perfectos hasta 10000:\n  ");
  for (int n = 2; n <= 10000; n++) {
    if (es_perfecto(n)) printf("%d ", n);
  }
  printf("\n\n");

  printf("--- Comandos de inspeccion ---\n");
  printf("  wasm-objdump -h build/09.wasm\n");
  printf("  wasm-objdump -x build/09.wasm | grep Export\n");
  printf("  wasm2wat build/09.wasm -o build/09.wat\n");

  return 0;
}
