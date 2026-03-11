#include <stdio.h>

// El "Hola Mundo" de WebAssembly.
//
// Compilar con gcc (nativo):
//   gcc -Wall -Wextra -std=c11 01_hello_wasm.c -o 01_hello_wasm
//   ./01_hello_wasm
//
// Compilar con emcc (web):
//   emcc 01_hello_wasm.c -o 01_hello_wasm.html
//   python3 -m http.server 8080
//   → Abrir http://localhost:8080/01_hello_wasm.html
//
// En el navegador: el texto aparece en el textarea de Emscripten
// y en la consola del navegador (F12 → Console).

int main() {
  printf("=== Hola desde WebAssembly! ===\n\n");
  printf("Este programa fue escrito en C,\n");
  printf("compilado a WebAssembly con Emscripten,\n");
  printf("y se ejecuta dentro de tu navegador.\n\n");
  printf("Todo lo que aprendiste en C aplica aqui.\n");
  return 0;
}
