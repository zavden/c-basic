#include <stdio.h>

// Cuando pasas un array a una función, decae a puntero.
// SIEMPRE debes pasar el tamaño como parámetro extra.

// Estas 3 declaraciones son EQUIVALENTES:
// void imprimir(int arr[], int n)
// void imprimir(int arr[5], int n)   // El 5 se ignora
// void imprimir(int *arr, int n)     // La verdad: es un puntero

void imprimir(int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int sumar(const int *arr, int n) {
  // const: promesa de no modificar el array
  int total = 0;
  for (int i = 0; i < n; i++) {
    total += arr[i];
  }
  return total;
}

void duplicar(int *arr, int n) {
  // Sin const: la función MODIFICA el array original
  for (int i = 0; i < n; i++) {
    arr[i] *= 2;
  }
}

int encontrar_maximo(const int *arr, int n) {
  int max = arr[0];
  for (int i = 1; i < n; i++) {
    if (arr[i] > max) {
      max = arr[i];
    }
  }
  return max;
}

int main() {
  int datos[] = {3, 7, 1, 9, 4, 6, 2};
  int n = sizeof(datos) / sizeof(datos[0]);

  printf("=== Array original ===\n");
  imprimir(datos, n);

  printf("\n=== Suma (const: no modifica) ===\n");
  printf("Suma = %d\n", sumar(datos, n));

  printf("\n=== Maximo ===\n");
  printf("Maximo = %d\n", encontrar_maximo(datos, n));

  printf("\n=== Duplicar (modifica el original!) ===\n");
  duplicar(datos, n);
  printf("Despues de duplicar: ");
  imprimir(datos, n);

  // sizeof dentro de la función da 8 (tamaño del puntero), no del array
  printf("\n=== sizeof: la trampa ===\n");
  printf("sizeof(datos) en main     = %zu bytes (array real)\n",
         sizeof(datos));
  printf("Dentro de funcion seria   = %zu bytes (solo puntero)\n",
         sizeof(int *));
  printf("Por eso SIEMPRE pasamos 'n' como parametro.\n");

  return 0;
}
