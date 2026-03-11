#include <stdio.h>

// Controlar el tamaño del stack con STACK_SIZE.
//
// Stack por defecto (64 KB):
//   emcc 06_stack_size.c -o build/06_default.html
//
// Stack de 1 MB:
//   emcc 06_stack_size.c -o build/06_1mb.html -s STACK_SIZE=1048576
//
// Stack de 4 MB:
//   emcc 06_stack_size.c -o build/06_4mb.html -s STACK_SIZE=4194304
//
// Con el stack por defecto, la recursión profunda causará stack overflow.

int fibonacci_recursivo(int n) {
  if (n <= 0) return 0;
  if (n == 1) return 1;
  return fibonacci_recursivo(n - 1) + fibonacci_recursivo(n - 2);
}

// Función con variables grandes en stack
void array_en_stack(int tamaño) {
  // Cuidado: esto va al stack, no al heap
  int arr[tamaño];  // VLA (Variable Length Array)

  printf("  Array de %d ints en stack (%zu bytes)... ", tamaño, sizeof(int) * (size_t)tamaño);

  for (int i = 0; i < tamaño; i++) {
    arr[i] = i * i;
  }

  long suma = 0;
  for (int i = 0; i < tamaño; i++) {
    suma += arr[i];
  }

  printf("OK (suma=%ld)\n", suma);
}

// Recursión profunda para probar límites del stack
int recursion_profunda(int profundidad, int acumulador) {
  if (profundidad <= 0) return acumulador;
  return recursion_profunda(profundidad - 1, acumulador + profundidad);
}

int main() {
  printf("=== Control de STACK_SIZE ===\n\n");

  // Fibonacci recursivo (usa mucho stack por la profundidad)
  printf("--- Fibonacci recursivo ---\n");
  for (int n = 10; n <= 35; n += 5) {
    printf("  fib(%d) = %d\n", n, fibonacci_recursivo(n));
  }

  // Arrays en stack (distintos tamaños)
  printf("\n--- Arrays en stack ---\n");
  array_en_stack(100);
  array_en_stack(1000);
  array_en_stack(10000);
  // array_en_stack(100000); ← puede causar stack overflow con stack default

  // Recursión profunda
  printf("\n--- Recursion profunda ---\n");
  int niveles[] = {100, 1000, 5000, 10000};
  for (int i = 0; i < 4; i++) {
    printf("  recursion(%d) = %d\n", niveles[i],
           recursion_profunda(niveles[i], 0));
  }

  printf("\nSi alguno falla, aumenta STACK_SIZE:\n");
  printf("  emcc ... -s STACK_SIZE=1048576  (1 MB)\n");
  printf("  emcc ... -s STACK_SIZE=4194304  (4 MB)\n\n");
  printf("Mejor practica: usar malloc() para datos grandes.\n");

  return 0;
}
