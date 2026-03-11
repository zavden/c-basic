#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Memory leak en un bucle: cada iteración pierde memoria.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 06_leak_en_bucle.c -o 06
//   valgrind --leak-check=full ./06
//
// Valgrind reportará:
//   definitely lost: múltiples bloques

char *crear_mensaje(int id) {
  char *msg = malloc(100);
  if (msg == NULL) return NULL;
  snprintf(msg, 100, "Mensaje #%d: datos del frame", id);
  return msg;
}

int main() {
  printf("=== Leak en bucle ===\n\n");

  // Simular un render loop que pierde memoria en cada frame
  printf("--- Bucle con leak ---\n");
  for (int frame = 0; frame < 5; frame++) {
    char *msg = crear_mensaje(frame);
    if (msg != NULL) {
      printf("  Frame %d: %s\n", frame, msg);
      // BUG: falta free(msg) en cada iteración
      // La variable 'msg' se sobreescribe en la siguiente iteración
      // → la memoria anterior se pierde para siempre
    }
  }
  // 5 bloques de 100 bytes = 500 bytes perdidos

  // VERSIÓN CORRECTA
  printf("\n--- Bucle sin leak ---\n");
  for (int frame = 0; frame < 5; frame++) {
    char *msg = crear_mensaje(frame);
    if (msg != NULL) {
      printf("  Frame %d: %s\n", frame, msg);
      free(msg);  // Liberar en cada iteración
    }
  }

  printf("\nEn un render loop real (60 FPS), perderías\n");
  printf("100 bytes * 60 = 6000 bytes/segundo.\n");
  printf("En una hora: ~21 MB perdidos.\n");

  return 0;
}

// CORRECCIÓN: free(msg) al final de cada iteración del bucle
