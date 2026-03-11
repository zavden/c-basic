#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Este programa está DISEÑADO para probar con Valgrind.
// Tiene errores de memoria INTENCIONALES (controlados).
// Compila con: gcc -g -Wall -Wextra -std=c11 14_valgrind_ejemplo.c -o 14
// Ejecuta con: valgrind --leak-check=full --show-leak-kinds=all ./14

// Cambia MODO para probar distintos errores:
// 0 = sin errores (limpio)
// 1 = memory leak
// 2 = lectura no inicializada
// 3 = escritura fuera de límites

#define MODO 0

int main() {
  printf("=== Ejemplo para Valgrind (MODO %d) ===\n\n", MODO);

#if MODO == 0
  // Código CORRECTO: Valgrind no reportará errores
  printf("--- Modo 0: Sin errores ---\n");
  int *arr = malloc(5 * sizeof(int));
  if (arr == NULL) return 1;

  for (int i = 0; i < 5; i++) {
    arr[i] = i * 10;
  }

  printf("Array: ");
  for (int i = 0; i < 5; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  free(arr);
  arr = NULL;
  printf("Todo correcto. Valgrind dira: 'no leaks are possible'\n");

#elif MODO == 1
  // MEMORY LEAK: malloc sin free
  printf("--- Modo 1: Memory leak ---\n");
  int *leak = malloc(100 * sizeof(int));
  if (leak == NULL) return 1;
  leak[0] = 42;
  printf("Reservamos 400 bytes y NO los liberamos.\n");
  printf("Valgrind dira: 'definitely lost: 400 bytes'\n");
  // Falta: free(leak);

#elif MODO == 2
  // LECTURA NO INICIALIZADA: malloc sin escribir antes de leer
  printf("--- Modo 2: Lectura no inicializada ---\n");
  int *uninit = malloc(5 * sizeof(int));
  if (uninit == NULL) return 1;
  // No inicializamos uninit[0]
  printf("Valor sin inicializar: %d\n", uninit[0]);
  printf("Valgrind dira: 'Conditional jump depends on uninitialised value'\n");
  free(uninit);

#elif MODO == 3
  // ESCRITURA FUERA DE LÍMITES
  printf("--- Modo 3: Buffer overflow ---\n");
  int *buf = malloc(3 * sizeof(int));
  if (buf == NULL) return 1;
  buf[0] = 1;
  buf[1] = 2;
  buf[2] = 3;
  buf[3] = 4;  // FUERA DE LÍMITES: solo hay 3 ints
  printf("Escribimos en buf[3] pero solo reservamos 3 ints.\n");
  printf("Valgrind dira: 'Invalid write of size 4'\n");
  free(buf);
#endif

  printf("\n=== Comandos de Valgrind ===\n");
  printf("Compilar:  gcc -g -Wall -Wextra -std=c11 programa.c -o programa\n");
  printf("Ejecutar:  valgrind --leak-check=full ./programa\n");
  printf("Detallado: valgrind --leak-check=full --show-leak-kinds=all "
         "--track-origins=yes ./programa\n");

  return 0;
}
