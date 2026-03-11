#include <stdio.h>
#include <stdlib.h>

// Inspeccionar punteros y arrays con GDB.
// Sesión sugerida:
//   (gdb) break 35
//   (gdb) run
//   (gdb) print ptr             ← dirección
//   (gdb) print *ptr            ← valor apuntado
//   (gdb) print arr             ← dirección del array
//   (gdb) print *arr@5          ← los 5 elementos
//   (gdb) print arr[3]          ← un elemento específico
//   (gdb) print &arr[0]         ← dirección del primer elemento
//   (gdb) print &arr[4]         ← dirección del último
//   (gdb) x/5dw arr             ← examinar 5 words en decimal

int main() {
  printf("=== Punteros y arrays en GDB ===\n\n");

  // Puntero a variable
  int valor = 42;
  int *ptr = &valor;
  printf("valor = %d, &valor = %p\n", valor, (void *)&valor);
  printf("ptr = %p, *ptr = %d\n", (void *)ptr, *ptr);

  // Array estático
  int arr[] = {10, 20, 30, 40, 50};
  int n = sizeof(arr) / sizeof(arr[0]);
  printf("\nArray: ");
  for (int i = 0; i < n; i++) printf("%d ", arr[i]);
  printf("\n");

  // Breakpoint aquí para inspeccionar
  printf("\n--- Inspeccionar aqui ---\n");

  // Puntero a array
  int *p = arr;
  printf("p = arr = %p\n", (void *)p);
  printf("p[2] = %d, *(p+2) = %d\n", p[2], *(p + 2));

  // Aritmética de punteros
  p++;
  printf("Despues de p++: *p = %d\n", *p);
  p += 2;
  printf("Despues de p+=2: *p = %d\n", *p);

  // Memoria dinámica
  int *heap = malloc(3 * sizeof(int));
  if (heap != NULL) {
    heap[0] = 100;
    heap[1] = 200;
    heap[2] = 300;

    // En GDB: print *heap@3
    printf("\nHeap: ");
    for (int i = 0; i < 3; i++) printf("%d ", heap[i]);
    printf("\n");

    free(heap);
    heap = NULL;  // Buena práctica
  }

  // Puntero NULL
  int *nulo = NULL;
  printf("\nnulo = %p (no desreferenciar!)\n", (void *)nulo);
  // *nulo = 5;  // ← SEGFAULT si se descomenta

  return 0;
}
