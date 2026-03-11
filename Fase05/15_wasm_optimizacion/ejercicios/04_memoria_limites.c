// RETO 04: Explorar límites de memoria en Wasm
//
// Tu tarea:
// 1. Compilar con memoria por defecto (16 MB):
//    emcc 04_memoria_limites.c -o build/04_default.html
//    → Ejecutar y ver cuántos bloques se pueden alocar
//
// 2. Compilar con 64 MB:
//    emcc 04_memoria_limites.c -o build/04_64mb.html -s INITIAL_MEMORY=67108864
//    → ¿Cuántos bloques ahora?
//
// 3. Compilar con memoria dinámica:
//    emcc 04_memoria_limites.c -o build/04_grow.html -s ALLOW_MEMORY_GROWTH=1
//    → ¿Cuántos bloques? ¿Se ve el crecimiento?
//
// 4. Compilar con memoria dinámica + límite:
//    emcc 04_memoria_limites.c -o build/04_limit.html \
//      -s ALLOW_MEMORY_GROWTH=1 -s MAXIMUM_MEMORY=67108864
//    → ¿Cuántos bloques máximo?
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOQUE_SIZE (1024 * 1024)  // 1 MB por bloque

int main() {
  printf("=== Limites de memoria en Wasm ===\n\n");

  printf("Tamaño de bloque: %d bytes (1 MB)\n\n", BLOQUE_SIZE);

  // Intentar alocar bloques de 1 MB hasta que falle
  int bloques = 0;
  size_t total = 0;

  printf("--- Alocando bloques de 1 MB ---\n");

  while (1) {
    void *ptr = malloc(BLOQUE_SIZE);
    if (ptr == NULL) {
      printf("  Bloque %d: FALLO (malloc retorno NULL)\n", bloques + 1);
      break;
    }

    // Escribir para asegurar que la memoria es real
    memset(ptr, 0xAA, BLOQUE_SIZE);

    bloques++;
    total += BLOQUE_SIZE;

    if (bloques <= 5 || bloques % 10 == 0) {
      printf("  Bloque %d: OK (total %.0f MB)\n",
             bloques, (double)total / (1024 * 1024));
    }

    // Seguridad: no alocar más de 512 MB
    if (total >= 512 * 1024 * 1024) {
      printf("  Limite de seguridad (512 MB) alcanzado.\n");
      break;
    }
  }

  printf("\n--- Resultado ---\n");
  printf("  Bloques alocados: %d\n", bloques);
  printf("  Total: %.0f MB\n\n", (double)total / (1024 * 1024));

  printf("NOTA: no hacemos free() a proposito para medir el maximo.\n");
  printf("En un programa real, siempre liberar con free().\n");

  return 0;
}

// TODO: Completa esta tabla:
//
// | Configuración                    | Bloques | Total (MB) |
// |---------------------------------|---------|-----------|
// | Default (16 MB)                 |         |           |
// | INITIAL_MEMORY=64 MB            |         |           |
// | ALLOW_MEMORY_GROWTH=1           |         |           |
// | GROWTH + MAXIMUM=64 MB          |         |           |
//
// 1. ¿Cuánta memoria usable hay con 16 MB default? ___
//    (Pista: parte se usa para stack y datos estáticos)
// 2. ¿ALLOW_MEMORY_GROWTH tiene algún límite por defecto? ___
// 3. ¿Qué pasa cuando malloc retorna NULL? ___
