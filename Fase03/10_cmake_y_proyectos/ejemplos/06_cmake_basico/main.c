#include <stdio.h>

// Este programa se compila con CMake, no con Makefile.
// Instrucciones:
//   cmake -B build
//   cmake --build build
//   ./build/hola_cmake

int main() {
  printf("=== Hola desde CMake! ===\n\n");
  printf("Este programa fue compilado con CMake.\n");
  printf("CMake genero el Makefile automaticamente.\n\n");

  printf("Pasos:\n");
  printf("  1. cmake -B build        (configurar)\n");
  printf("  2. cmake --build build   (compilar)\n");
  printf("  3. ./build/hola_cmake    (ejecutar)\n");

  return 0;
}
