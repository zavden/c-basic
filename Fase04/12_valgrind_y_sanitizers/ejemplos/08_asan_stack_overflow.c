#include <stdio.h>

// Stack buffer overflow detectado por AddressSanitizer.
// ¡Valgrind NO detecta este tipo de error!
// Verificar con:
//   gcc -g -O0 -fsanitize=address -std=c11 08_asan_stack_overflow.c -o 08
//   ./08
//
// ASan reportará:
//   stack-buffer-overflow on address 0x...

void funcion_vulnerable() {
  int buffer[4];  // Solo 4 elementos (índices 0-3)

  // Escritura válida
  for (int i = 0; i < 4; i++) {
    buffer[i] = i * 10;
  }

  // BUG: escribir fuera del buffer en el stack
  buffer[4] = 40;   // 1 posición después del final
  buffer[5] = 50;   // 2 posiciones después

  printf("buffer[4] = %d (fuera de limites en stack!)\n", buffer[4]);
  printf("buffer[5] = %d (corrompe el stack!)\n", buffer[5]);
}

int main() {
  printf("=== ASan: stack buffer overflow ===\n\n");

  printf("Sin ASan, este programa puede 'funcionar'.\n");
  printf("Con ASan, se detecta inmediatamente.\n");
  printf("Valgrind NO detecta overflows en el stack.\n\n");

  funcion_vulnerable();

  printf("\nSi llegas aqui sin ASan, tuviste 'suerte'.\n");
  return 0;
}

// CORRECCIÓN: solo acceder a buffer[0..3]
// Este es un caso donde ASan es SUPERIOR a Valgrind.
