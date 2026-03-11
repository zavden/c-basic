// RETO 01: Compilar tu primer programa a WebAssembly
//
// Tu tarea:
// 1. Instalar Emscripten (ver Theory/02_instalar_emscripten.md)
// 2. Compilar este archivo con emcc:
//    emcc 01_compilar_primer_wasm.c -o 01.html
// 3. Verificar que se generaron 3 archivos:
//    ls -lh 01.html 01.js 01.wasm
// 4. Servir con un servidor local:
//    python3 -m http.server 8080
// 5. Abrir http://localhost:8080/01.html en el navegador
// 6. Verificar que el output aparece en la página y en la consola (F12)
//
// PREGUNTAS (responde al final del archivo):
// - ¿Cuánto pesa el archivo .wasm?
// - ¿Y el .js?
// - ¿Qué pasa si abres 01.html directamente como file:// ?

#include <stdio.h>

int factorial(int n) {
  if (n <= 1) return 1;
  return n * factorial(n - 1);
}

int fibonacci(int n) {
  if (n <= 0) return 0;
  if (n == 1) return 1;
  int a = 0, b = 1;
  for (int i = 2; i <= n; i++) {
    int temp = a + b;
    a = b;
    b = temp;
  }
  return b;
}

int main() {
  printf("=== Mi primer programa en WebAssembly ===\n\n");

  printf("--- Factoriales ---\n");
  for (int i = 0; i <= 10; i++) {
    printf("  %2d! = %d\n", i, factorial(i));
  }

  printf("\n--- Fibonacci ---\n");
  for (int i = 0; i <= 15; i++) {
    printf("  fib(%2d) = %d\n", i, fibonacci(i));
  }

  printf("\nSi ves esto en el navegador, funciona!\n");
  return 0;
}

// TODO: Responde aquí:
// 1. Tamaño del .wasm: ___
// 2. Tamaño del .js: ___
// 3. ¿Funciona como file://? ___
