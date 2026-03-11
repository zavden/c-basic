#include <stdio.h>

// Esta es la TRAMPA más importante de arrays en C:
// sizeof(arr) dentro de una función da el tamaño del PUNTERO, no del array.

void funcion_mala(int arr[]) {
  // arr[] es MENTIRA: el compilador lo trata como int*
  int n = sizeof(arr) / sizeof(arr[0]);
  printf("  Dentro de funcion (MAL):\n");
  printf("    sizeof(arr)    = %zu (tamano del puntero!)\n", sizeof(arr));
  printf("    sizeof(arr[0]) = %zu\n", sizeof(arr[0]));
  printf("    n calculado    = %d (INCORRECTO)\n", n);
}

void funcion_buena(int *arr, int n) {
  printf("  Dentro de funcion (BIEN):\n");
  printf("    n recibido = %d (correcto, pasado como parametro)\n", n);
  printf("    Elementos: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  int datos[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
  int n = sizeof(datos) / sizeof(datos[0]);

  printf("=== En main (sizeof funciona correctamente) ===\n");
  printf("  sizeof(datos)    = %zu bytes\n", sizeof(datos));
  printf("  sizeof(datos[0]) = %zu bytes\n", sizeof(datos[0]));
  printf("  n = %zu / %zu = %d elementos\n\n", sizeof(datos),
         sizeof(datos[0]), n);

  printf("=== Llamando a funcion SIN pasar tamano ===\n");
  funcion_mala(datos);

  printf("\n=== Llamando a funcion CON tamano ===\n");
  funcion_buena(datos, n);

  // Macro para calcular tamaño (solo funciona en el scope donde se declaró)
  printf("\n=== Macro para calcular tamano (solo en scope local) ===\n");
  #define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))
  printf("  ARRAY_SIZE(datos) = %zu\n", ARRAY_SIZE(datos));
  // OJO: esta macro NO funciona dentro de funciones que reciben el array
  // porque ahí sizeof(arr) da el tamaño del puntero.

  return 0;
}
