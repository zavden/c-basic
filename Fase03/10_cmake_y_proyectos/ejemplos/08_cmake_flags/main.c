#include <stdio.h>

// Demostración de flags de compilación en CMake.
// CMakeLists.txt configura Debug y Release automáticamente.

int main() {
  printf("=== CMake: Flags de Compilacion ===\n\n");

#ifdef DEBUG_MODE
  printf("Compilado en modo DEBUG.\n");
  printf("  Optimizacion: O0 (sin optimizar)\n");
  printf("  Debug info: -g (activada)\n");
#else
  printf("Compilado en modo RELEASE.\n");
  printf("  Optimizacion: O2 (optimizado)\n");
  printf("  Debug info: desactivada\n");
#endif

  printf("\nPara cambiar el modo:\n");
  printf("  cmake -B build -DCMAKE_BUILD_TYPE=Debug\n");
  printf("  cmake -B build -DCMAKE_BUILD_TYPE=Release\n");

  // Verificar que los warnings están activos
  // (Descomentar para probar que -Wall detecta esto):
  // int x;
  // printf("%d\n", x);  // Warning: uninitialized

  return 0;
}
