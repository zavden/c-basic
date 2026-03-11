#include <stdio.h>
#include <stdlib.h>

int main() {
  // Un array dinámico es memoria reservada con malloc cuyo tamaño
  // se decide en EJECUCIÓN (no en compilación).
  // En Python: lista = [0] * n (trivial)
  // En C: int *arr = malloc(n * sizeof(int))

  int n;
  printf("Cuantos numeros quieres almacenar? ");
  scanf("%d", &n);

  if (n <= 0) {
    printf("Tamano invalido.\n");
    return 1;
  }

  // Reservar espacio para n enteros
  int *arr = malloc(n * sizeof(int));
  if (arr == NULL) {
    printf("Error: no se pudo reservar memoria para %d enteros\n", n);
    return 1;
  }

  printf("\nReservados %d enteros (%zu bytes) en el heap.\n", n,
         n * sizeof(int));

  // Llenar el array
  for (int i = 0; i < n; i++) {
    arr[i] = (i + 1) * 10;  // arr[i] funciona igual que con arrays estáticos
  }

  // Imprimir
  printf("\nContenido del array dinamico:\n");
  for (int i = 0; i < n; i++) {
    printf("  arr[%d] = %d  (direccion: %p)\n", i, arr[i], (void *)&arr[i]);
  }

  // Verificar que es contiguo (igual que un array estático)
  printf("\nEs contiguo? Separacion entre elementos:\n");
  printf("  &arr[1] - &arr[0] = %zu bytes (sizeof(int))\n",
         (size_t)((char *)&arr[1] - (char *)&arr[0]));

  // Calcular suma
  int suma = 0;
  for (int i = 0; i < n; i++) {
    suma += arr[i];
  }
  printf("\nSuma de todos los elementos: %d\n", suma);

  // Liberar
  free(arr);
  arr = NULL;

  printf("\nMemoria liberada correctamente.\n");

  // Lo que NO puedes hacer con arrays estáticos:
  // int arr_estatico[n];  // VLA: funciona en C99/C11 pero es controversial
  //                       // y no soportado en todos los compiladores
  // malloc es la forma portable y recomendada.

  return 0;
}
