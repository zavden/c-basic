#include <stdio.h>

int main() {
  // El nombre del array ES la dirección de su primer elemento.
  // arr == &arr[0] en casi todos los contextos.

  int arr[5] = {10, 20, 30, 40, 50};

  printf("=== arr y &arr[0] son lo mismo ===\n");
  printf("arr      = %p\n", (void *)arr);
  printf("&arr[0]  = %p\n", (void *)&arr[0]);

  if (arr == &arr[0]) {
    printf("arr == &arr[0] -> SI, son la misma direccion.\n");
  }

  // Dirección de cada elemento: contiguas, separadas por sizeof(int)
  printf("\n=== Direcciones de cada elemento ===\n");
  for (int i = 0; i < 5; i++) {
    printf("  &arr[%d] = %p  (valor: %d)\n", i, (void *)&arr[i], arr[i]);
  }

  printf("\nSeparacion entre elementos: %zu bytes (sizeof(int))\n",
         (size_t)((char *)&arr[1] - (char *)&arr[0]));

  // sizeof del array completo vs sizeof de un puntero
  printf("\n=== sizeof: array vs puntero ===\n");
  printf("sizeof(arr)    = %zu bytes (array completo: 5 x 4)\n",
         sizeof(arr));
  printf("sizeof(&arr[0]) = %zu bytes (solo un puntero)\n",
         sizeof(&arr[0]));
  printf("sizeof(arr[0]) = %zu bytes (un solo int)\n", sizeof(arr[0]));

  // Otros tipos: la separación cambia
  printf("\n=== Array de doubles ===\n");
  double decimales[] = {1.1, 2.2, 3.3};
  for (int i = 0; i < 3; i++) {
    printf("  &decimales[%d] = %p\n", i, (void *)&decimales[i]);
  }
  printf("Separacion: %zu bytes (sizeof(double))\n",
         (size_t)((char *)&decimales[1] - (char *)&decimales[0]));

  return 0;
}
