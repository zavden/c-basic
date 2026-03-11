#include <stdio.h>
#include <stdlib.h>

void imprimir_array(const int *arr, int n) {
  printf("  [");
  for (int i = 0; i < n; i++) {
    printf("%d", arr[i]);
    if (i < n - 1) printf(", ");
  }
  printf("] (%d elementos)\n", n);
}

int main() {
  // realloc cambia el tamaño de un bloque existente.
  // Preserva los datos existentes.

  // Empezar con 3 elementos
  int capacidad = 3;
  int tamano = 0;
  int *arr = malloc(capacidad * sizeof(int));
  if (arr == NULL) return 1;

  printf("=== Array inicial (capacidad %d) ===\n", capacidad);
  printf("Direccion inicial: %p\n", (void *)arr);

  // Llenar los 3 primeros
  arr[tamano++] = 10;
  arr[tamano++] = 20;
  arr[tamano++] = 30;
  imprimir_array(arr, tamano);

  // Necesitamos más espacio: duplicar capacidad
  printf("\n=== Redimensionar a %d ===\n", capacidad * 2);
  capacidad *= 2;

  // SIEMPRE usar variable temporal con realloc
  int *temp = realloc(arr, capacidad * sizeof(int));
  if (temp == NULL) {
    printf("Error al redimensionar\n");
    free(arr);  // arr sigue siendo válido si realloc falla
    return 1;
  }
  arr = temp;  // Actualizar el puntero (puede haber cambiado)

  printf("Direccion despues de realloc: %p\n", (void *)arr);
  printf("Datos preservados:\n");
  imprimir_array(arr, tamano);

  // Añadir más elementos
  arr[tamano++] = 40;
  arr[tamano++] = 50;
  arr[tamano++] = 60;
  printf("Despues de anadir 3 mas:\n");
  imprimir_array(arr, tamano);

  // Redimensionar otra vez
  printf("\n=== Redimensionar a %d ===\n", capacidad * 2);
  capacidad *= 2;
  temp = realloc(arr, capacidad * sizeof(int));
  if (temp == NULL) {
    free(arr);
    return 1;
  }
  arr = temp;

  // Llenar hasta 10
  while (tamano < 10) {
    arr[tamano] = (tamano + 1) * 10;
    tamano++;
  }
  printf("Array final:\n");
  imprimir_array(arr, tamano);

  // La TRAMPA de realloc: NUNCA hagas esto
  printf("\n=== Trampa a evitar ===\n");
  printf("MAL:  arr = realloc(arr, nuevo_tam);\n");
  printf("      Si falla, arr = NULL y pierdes el original (leak).\n");
  printf("BIEN: temp = realloc(arr, nuevo_tam);\n");
  printf("      if (temp) arr = temp;\n");

  free(arr);
  arr = NULL;

  return 0;
}
