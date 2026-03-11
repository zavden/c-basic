#include <stdio.h>

// Punteros en Wasm: son offsets en la memoria lineal.
//
// Compilar nativo: gcc -Wall -std=c11 06_punteros_en_wasm.c -o 06
// Compilar wasm:   emcc 06_punteros_en_wasm.c -o 06.html
//
// En C nativo, un puntero es una dirección de memoria virtual (64 bits).
// En Wasm, un puntero es un offset en un ArrayBuffer (32 bits).
// Pero desde tu código C, TODO funciona igual.

void swap(int *a, int *b) {
  int temp = *a;
  *a = *b;
  *b = temp;
}

void invertir_array(int *arr, int n) {
  for (int i = 0; i < n / 2; i++) {
    swap(&arr[i], &arr[n - 1 - i]);
  }
}

void imprimir_array(const int *arr, int n) {
  printf("  [");
  for (int i = 0; i < n; i++) {
    if (i > 0) printf(", ");
    printf("%d", arr[i]);
  }
  printf("]\n");
}

int main() {
  printf("=== Punteros en WebAssembly ===\n\n");

  // Los punteros son más pequeños en Wasm (32 bits vs 64 bits)
  printf("sizeof(int*)  = %zu bytes\n", sizeof(int *));
  printf("sizeof(void*) = %zu bytes\n\n", sizeof(void *));

  // Puntero a variable
  int x = 42;
  int *ptr = &x;
  printf("x = %d, &x = %p\n", x, (void *)&x);
  printf("*ptr = %d, ptr = %p\n\n", *ptr, (void *)ptr);

  // Array y aritmética de punteros
  int arr[] = {10, 20, 30, 40, 50};
  int n = 5;

  printf("Array original:\n");
  imprimir_array(arr, n);

  // Acceso via puntero
  printf("\nAcceso via puntero:\n");
  int *p = arr;
  for (int i = 0; i < n; i++) {
    printf("  *(p+%d) = %d  [addr: %p]\n", i, *(p + i), (void *)(p + i));
  }

  // Swap
  printf("\nSwap arr[0] y arr[4]:\n");
  swap(&arr[0], &arr[4]);
  imprimir_array(arr, n);

  // Invertir
  printf("\nInvertir completo:\n");
  invertir_array(arr, n);
  imprimir_array(arr, n);

  // Nota: las direcciones en Wasm son offsets pequeños (ej: 0x10000-0xFFFFF)
  // En nativo son direcciones virtuales grandes (ej: 0x7FFF...)
  printf("\nNota: observa que las direcciones en Wasm son\n");
  printf("numeros mas pequenos que en nativo (offsets de 32 bits).\n");

  return 0;
}
