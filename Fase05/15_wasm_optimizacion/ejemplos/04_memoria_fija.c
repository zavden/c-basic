#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Controlar la memoria con TOTAL_MEMORY / INITIAL_MEMORY.
//
// Memoria por defecto (16 MB):
//   emcc 04_memoria_fija.c -o build/04_default.html
//
// Memoria fija de 64 MB:
//   emcc 04_memoria_fija.c -o build/04_64mb.html -s INITIAL_MEMORY=67108864
//
// Memoria fija de 4 MB (mínima):
//   emcc 04_memoria_fija.c -o build/04_4mb.html -s INITIAL_MEMORY=4194304
//   → Probablemente falle si se intenta alocar mucho

#define MB (1024 * 1024)

void imprimir_memoria() {
  printf("sizeof(void*) = %zu bytes\n", sizeof(void *));
  printf("sizeof(int)   = %zu bytes\n", sizeof(int));
  printf("sizeof(long)  = %zu bytes\n\n", sizeof(long));
}

int probar_alocacion(size_t bytes) {
  printf("  malloc(%zu bytes = %.1f MB)... ", bytes, (double)bytes / MB);
  void *ptr = malloc(bytes);
  if (ptr == NULL) {
    printf("FALLO (NULL)\n");
    return 0;
  }
  // Escribir algo para asegurar que la memoria es usable
  memset(ptr, 0xAA, bytes);
  printf("OK (ptr=%p)\n", ptr);
  free(ptr);
  return 1;
}

int main() {
  printf("=== Control de memoria fija ===\n\n");

  imprimir_memoria();

  // Probar distintos tamaños
  printf("--- Probando alocaciones ---\n");
  probar_alocacion(1 * MB);
  probar_alocacion(4 * MB);
  probar_alocacion(8 * MB);
  probar_alocacion(16 * MB);
  probar_alocacion(32 * MB);
  probar_alocacion(64 * MB);
  probar_alocacion(128 * MB);

  printf("\nLas alocaciones que fallan indican que la memoria\n");
  printf("total del modulo Wasm no es suficiente.\n\n");
  printf("Soluciones:\n");
  printf("  1. -s INITIAL_MEMORY=N (aumentar memoria fija)\n");
  printf("  2. -s ALLOW_MEMORY_GROWTH=1 (crecimiento dinamico)\n");

  return 0;
}
