#include <stdio.h>

int main() {
  // ptr + n avanza n * sizeof(tipo) bytes, no n bytes.
  // El compilador hace la multiplicación por ti.

  int arr[5] = {10, 20, 30, 40, 50};
  int *ptr = arr;

  printf("=== Avanzar con ptr + n ===\n");
  for (int i = 0; i < 5; i++) {
    printf("  ptr + %d = %p -> *(ptr + %d) = %d\n", i, (void *)(ptr + i), i,
           *(ptr + i));
  }

  // Comparar con char*: avanza 1 byte cada vez
  printf("\n=== Comparacion: int* vs char* ===\n");
  char texto[] = "ABCD";
  char *cptr = texto;

  printf("char* (avanza 1 byte):\n");
  for (int i = 0; i < 4; i++) {
    printf("  cptr + %d = %p -> '%c'\n", i, (void *)(cptr + i), *(cptr + i));
  }

  printf("int* (avanza 4 bytes):\n");
  for (int i = 0; i < 5; i++) {
    printf("  ptr + %d  = %p -> %d\n", i, (void *)(ptr + i), *(ptr + i));
  }

  // Avanzar el puntero con ptr++
  printf("\n=== Avanzar con ptr++ ===\n");
  int *movil = arr;
  printf("Inicio:   *movil = %d (ptr = %p)\n", *movil, (void *)movil);
  movil++;
  printf("movil++:  *movil = %d (ptr = %p)\n", *movil, (void *)movil);
  movil++;
  printf("movil++:  *movil = %d (ptr = %p)\n", *movil, (void *)movil);

  // Retroceder con ptr--
  movil--;
  printf("movil--:  *movil = %d (ptr = %p)\n", *movil, (void *)movil);

  // Restar punteros: da la distancia en ELEMENTOS
  printf("\n=== Restar punteros ===\n");
  int *inicio = &arr[0];
  int *fin = &arr[4];
  printf("&arr[4] - &arr[0] = %td elementos\n", fin - inicio);
  printf("(No %zu bytes, sino %td elementos)\n",
         (size_t)((char *)fin - (char *)inicio), fin - inicio);

  return 0;
}
