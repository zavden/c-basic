#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Este programa demuestra cómo usar AddressSanitizer y UBSan.
// Compila con distintos flags para detectar distintos errores.
//
// MODO 0: Sin errores (limpio)
// MODO 1: Heap buffer overflow (detectado por ASan)
// MODO 2: Signed integer overflow (detectado por UBSan)
// MODO 3: Stack buffer overflow (detectado por ASan)
//
// Compilar:
//   gcc -g -fsanitize=address   -o 13 13_sanitizer_demo.c  (para MODO 1,3)
//   gcc -g -fsanitize=undefined -o 13 13_sanitizer_demo.c  (para MODO 2)
//   gcc -g -fsanitize=address,undefined -o 13 13_sanitizer_demo.c  (ambos)

#define MODO 0

int main() {
  printf("=== Sanitizer Demo (MODO %d) ===\n\n", MODO);

#if MODO == 0
  printf("--- Modo 0: Codigo limpio ---\n");
  int *arr = malloc(5 * sizeof(int));
  if (arr == NULL) return 1;

  for (int i = 0; i < 5; i++) {
    arr[i] = i * 10;
    printf("  arr[%d] = %d\n", i, arr[i]);
  }
  free(arr);
  printf("\nSin errores. Los sanitizers no reportaran nada.\n");

#elif MODO == 1
  printf("--- Modo 1: Heap buffer overflow ---\n");
  int *arr = malloc(5 * sizeof(int));
  if (arr == NULL) return 1;

  for (int i = 0; i < 5; i++) arr[i] = i;

  // Escritura fuera del bloque reservado
  arr[5] = 999;  // 1 posición más allá del bloque
  printf("arr[5] = %d (fuera de limites!)\n", arr[5]);

  free(arr);
  printf("\nASan reportara:\n");
  printf("  'heap-buffer-overflow on address ...'\n");
  printf("  'WRITE of size 4 at ...'\n");

#elif MODO == 2
  printf("--- Modo 2: Signed integer overflow ---\n");
  int a = 2147483647;  // INT_MAX
  printf("a = %d (INT_MAX)\n", a);

  int b = a + 1;  // SIGNED OVERFLOW: UB en C
  printf("a + 1 = %d (overflow!)\n", b);

  printf("\nUBSan reportara:\n");
  printf("  'runtime error: signed integer overflow: '\n");
  printf("  '2147483647 + 1 cannot be represented in type int'\n");

#elif MODO == 3
  printf("--- Modo 3: Stack buffer overflow ---\n");
  char buffer[8];

  // Escritura fuera del buffer del stack
  strcpy(buffer, "AAAAAAAAAAAAAAA");  // 15 chars en buffer de 8

  printf("buffer = \"%s\"\n", buffer);
  printf("\nASan reportara:\n");
  printf("  'stack-buffer-overflow on address ...'\n");
#endif

  printf("\n=== Comandos de compilacion ===\n");
  printf("ASan:          gcc -g -fsanitize=address programa.c\n");
  printf("UBSan:         gcc -g -fsanitize=undefined programa.c\n");
  printf("Ambos:         gcc -g -fsanitize=address,undefined programa.c\n");
  printf("Con Valgrind:  gcc -g programa.c && valgrind ./a.out\n");
  printf("\nNOTA: ASan y Valgrind NO se pueden usar a la vez.\n");

  return 0;
}
