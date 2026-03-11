#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Memoria con crecimiento dinámico: ALLOW_MEMORY_GROWTH=1.
//
// Compilar:
//   emcc 05_memoria_dinamica.c -o build/05.html -s ALLOW_MEMORY_GROWTH=1
//
// Con límite máximo:
//   emcc 05_memoria_dinamica.c -o build/05.html \
//     -s ALLOW_MEMORY_GROWTH=1 -s MAXIMUM_MEMORY=134217728
//
// Observar en la consola cómo la memoria crece bajo demanda.

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#define MB (1024 * 1024)

void reportar_memoria() {
#ifdef __EMSCRIPTEN__
  int total = EM_ASM_INT(return HEAP8.length);
  printf("  Memoria total actual: %d bytes (%.1f MB)\n", total, (double)total / MB);
#else
  printf("  (info de memoria solo disponible en Wasm)\n");
#endif
}

int main() {
  printf("=== Memoria con crecimiento dinamico ===\n\n");

  reportar_memoria();

  // Alocar memoria incrementalmente y observar el crecimiento
  printf("\n--- Alocaciones progresivas ---\n");

  size_t total_alocado = 0;
  int bloques = 0;
  size_t bloque_size = 4 * MB;

  for (int i = 0; i < 10; i++) {
    printf("\nIntento %d: malloc(%.0f MB)...\n", i + 1, (double)bloque_size / MB);

    void *ptr = malloc(bloque_size);
    if (ptr == NULL) {
      printf("  FALLO: no se pudo alocar.\n");
      break;
    }

    // Escribir para forzar el uso real de memoria
    memset(ptr, 0, bloque_size);

    total_alocado += bloque_size;
    bloques++;
    printf("  OK. Total alocado: %.0f MB (%d bloques)\n",
           (double)total_alocado / MB, bloques);
    reportar_memoria();

    // No hacemos free a propósito para ver el crecimiento
  }

  printf("\n--- Resultado ---\n");
  printf("Bloques alocados: %d\n", bloques);
  printf("Total alocado: %.0f MB\n", (double)total_alocado / MB);
  reportar_memoria();

  printf("\nCon ALLOW_MEMORY_GROWTH=1, la memoria crece bajo demanda.\n");
  printf("Sin este flag, malloc habria retornado NULL al exceder 16 MB.\n");

  return 0;
}
