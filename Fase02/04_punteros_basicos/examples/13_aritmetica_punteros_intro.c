#include <stdio.h>

int main() {
  // Cuando sumas 1 a un puntero, NO avanza 1 byte.
  // Avanza sizeof(tipo) bytes. El compilador lo calcula por ti.

  int arr[] = {10, 20, 30, 40, 50};
  int *ptr = arr;  // arr decae a puntero a su primer elemento

  printf("=== Aritmética de punteros con int* ===\n");
  printf("ptr     = %p -> *ptr     = %d\n", (void *)ptr, *ptr);
  printf("ptr + 1 = %p -> *(ptr+1) = %d\n", (void *)(ptr + 1), *(ptr + 1));
  printf("ptr + 2 = %p -> *(ptr+2) = %d\n", (void *)(ptr + 2), *(ptr + 2));
  printf("ptr + 3 = %p -> *(ptr+3) = %d\n", (void *)(ptr + 3), *(ptr + 3));
  printf("ptr + 4 = %p -> *(ptr+4) = %d\n", (void *)(ptr + 4), *(ptr + 4));

  // Observa las direcciones: cada una está 4 bytes después de la anterior
  // porque sizeof(int) = 4
  printf("\nDiferencia entre direcciones consecutivas:\n");
  printf("  (ptr+1) - (ptr+0) en bytes = %zu\n",
         (size_t)((char *)(ptr + 1) - (char *)ptr));

  printf("\n=== Comparación: int* vs char* ===\n");
  char texto[] = "ABCDE";
  char *cptr = texto;

  printf("Con char* (avanza 1 byte cada vez):\n");
  for (int i = 0; i < 5; i++) {
    printf("  cptr + %d = %p -> '%c'\n", i, (void *)(cptr + i), *(cptr + i));
  }

  printf("\nCon int* (avanza 4 bytes cada vez):\n");
  for (int i = 0; i < 5; i++) {
    printf("  ptr + %d = %p -> %d\n", i, (void *)(ptr + i), *(ptr + i));
  }

  // Restar punteros: te dice cuántos ELEMENTOS hay entre ellos
  printf("\n=== Restar punteros ===\n");
  int *inicio = &arr[0];
  int *fin = &arr[4];
  printf("fin - inicio = %td elementos (no bytes)\n", fin - inicio);  // 4

  return 0;
}
