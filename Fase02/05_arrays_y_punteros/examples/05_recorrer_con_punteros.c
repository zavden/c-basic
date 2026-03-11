#include <stdio.h>

int main() {
  // Tres formas de recorrer un array.
  // Las tres producen el mismo resultado.

  int arr[] = {5, 10, 15, 20, 25, 30};
  int n = sizeof(arr) / sizeof(arr[0]);

  // Método 1: índice clásico (más legible, como Python)
  printf("=== Metodo 1: indice ===\n");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // Método 2: puntero + desplazamiento
  printf("\n=== Metodo 2: *(arr + i) ===\n");
  for (int i = 0; i < n; i++) {
    printf("%d ", *(arr + i));
  }
  printf("\n");

  // Método 3: puntero que avanza (idiomático en C de bajo nivel)
  printf("\n=== Metodo 3: puntero que avanza ===\n");
  int *ptr = arr;
  int *fin = arr + n;  // Puntero "one past the end" (un pasado el final)

  while (ptr < fin) {
    printf("%d ", *ptr);
    ptr++;
  }
  printf("\n");

  // Método 3 con for (más compacto)
  printf("\n=== Metodo 3b: for con puntero ===\n");
  for (int *p = arr; p < arr + n; p++) {
    printf("%d ", *p);
  }
  printf("\n");

  // Ventaja del método 3: modificar mientras recorres
  printf("\n=== Duplicar cada elemento con puntero ===\n");
  for (int *p = arr; p < arr + n; p++) {
    *p *= 2;
  }
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  // "One past the end" es legal para comparar, pero NO para desreferenciar
  // int *fin = arr + n;
  // *fin -> COMPORTAMIENTO INDEFINIDO (lee fuera del array)
  // fin es solo una "barrera" para saber cuándo parar

  return 0;
}
