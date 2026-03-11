#include <stdio.h>

int main() {
  // arr[i] es EXACTAMENTE lo mismo que *(arr + i).
  // El operador [] es azúcar sintáctica para aritmética de punteros.

  int arr[5] = {10, 20, 30, 40, 50};

  printf("=== arr[i] vs *(arr + i) ===\n");
  for (int i = 0; i < 5; i++) {
    printf("  arr[%d] = %d   *(arr + %d) = %d   %s\n", i, arr[i], i,
           *(arr + i), arr[i] == *(arr + i) ? "(iguales)" : "(ERROR)");
  }

  // Con un puntero explícito: también funciona []
  int *ptr = arr;
  printf("\n=== ptr[i] vs *(ptr + i) ===\n");
  for (int i = 0; i < 5; i++) {
    printf("  ptr[%d] = %d   *(ptr + %d) = %d\n", i, ptr[i], i, *(ptr + i));
  }

  // La curiosidad más rara de C: i[arr] == arr[i]
  // Porque a[b] = *(a+b) = *(b+a) = b[a]
  printf("\n=== La curiosidad: i[arr] ===\n");
  printf("  arr[2] = %d\n", arr[2]);
  printf("  2[arr] = %d  (si, funciona!)\n", 2 [arr]);
  printf("  (Nunca uses esto en codigo real)\n");

  // Escribir con ambas notaciones
  printf("\n=== Escribir con ambas notaciones ===\n");
  int datos[4] = {0, 0, 0, 0};

  datos[0] = 11;           // Índice
  *(datos + 1) = 22;       // Aritmética de punteros
  ptr = datos;
  ptr[2] = 33;             // Índice sobre puntero
  *(ptr + 3) = 44;         // Aritmética sobre puntero

  printf("  datos = {%d, %d, %d, %d}\n", datos[0], datos[1], datos[2],
         datos[3]);

  // Demostrar que la función [] opera sobre el tipo correcto
  printf("\n=== Con doubles ===\n");
  double vals[] = {1.1, 2.2, 3.3};
  double *dptr = vals;
  for (int i = 0; i < 3; i++) {
    printf("  dptr[%d] = %.1f   *(dptr + %d) = %.1f\n", i, dptr[i], i,
           *(dptr + i));
  }

  return 0;
}
