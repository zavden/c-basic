#include <stdio.h>

// Compilar Wasm standalone (sin glue code JS).
//
// Modo normal (con glue code):
//   emcc 11_wasm_standalone.c -o build/11_normal.html
//   → 11_normal.html + 11_normal.js + 11_normal.wasm
//
// Modo standalone:
//   emcc 11_wasm_standalone.c -o build/11_standalone.wasm
//   → Solo 11_standalone.wasm
//
// El standalone se carga manualmente con la API WebAssembly de JS.
// Es el binario más pequeño posible, pero tú manejas todo.
//
// Para WASI standalone:
//   emcc 11_wasm_standalone.c -o build/11_wasi.wasm -s STANDALONE_WASM
//   wasmtime build/11_wasi.wasm

// Funciones simples que no dependen del runtime de Emscripten
int sumar(int a, int b) {
  return a + b;
}

int factorial(int n) {
  int r = 1;
  for (int i = 2; i <= n; i++) r *= i;
  return r;
}

int fibonacci(int n) {
  if (n <= 0) return 0;
  if (n == 1) return 1;
  int a = 0, b = 1;
  for (int i = 2; i <= n; i++) {
    int t = a + b;
    a = b;
    b = t;
  }
  return b;
}

int es_primo(int n) {
  if (n < 2) return 0;
  for (int i = 2; i * i <= n; i++) {
    if (n % i == 0) return 0;
  }
  return 1;
}

int main() {
  printf("=== Wasm standalone ===\n\n");

  printf("sumar(3, 7) = %d\n", sumar(3, 7));
  printf("factorial(10) = %d\n", factorial(10));
  printf("fibonacci(20) = %d\n", fibonacci(20));
  printf("es_primo(97) = %d\n\n", es_primo(97));

  printf("Primos hasta 50: ");
  for (int n = 2; n <= 50; n++) {
    if (es_primo(n)) printf("%d ", n);
  }
  printf("\n\n");

  printf("En modo standalone, este programa se puede ejecutar con:\n");
  printf("  wasmtime 11_standalone.wasm\n");
  printf("  wasmer 11_standalone.wasm\n\n");
  printf("O cargar manualmente en JS:\n");
  printf("  const {instance} = await WebAssembly.instantiateStreaming(\n");
  printf("    fetch('11_standalone.wasm'));\n");
  printf("  console.log(instance.exports.sumar(3, 7));\n");

  return 0;
}
