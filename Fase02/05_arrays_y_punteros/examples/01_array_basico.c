#include <stdio.h>

int main() {
  // Declarar, inicializar y recorrer un array.
  // En Python: lista = [10, 20, 30, 40, 50]
  // En C: el tamaño es FIJO y todos los elementos son del mismo tipo.

  int numeros[5] = {10, 20, 30, 40, 50};

  // Acceso por índice (igual que en Python)
  printf("=== Acceso por indice ===\n");
  printf("numeros[0] = %d\n", numeros[0]);  // 10
  printf("numeros[2] = %d\n", numeros[2]);  // 30
  printf("numeros[4] = %d\n", numeros[4]);  // 50

  // Recorrer con for
  printf("\n=== Recorrer con for ===\n");
  int tamano = sizeof(numeros) / sizeof(numeros[0]);  // 20/4 = 5
  printf("Tamano del array: %d elementos\n", tamano);

  for (int i = 0; i < tamano; i++) {
    printf("  numeros[%d] = %d\n", i, numeros[i]);
  }

  // Modificar elementos
  numeros[2] = 999;
  printf("\nDespues de numeros[2] = 999:\n");
  for (int i = 0; i < tamano; i++) {
    printf("  %d", numeros[i]);
  }
  printf("\n");

  // Distintas formas de inicializar
  printf("\n=== Formas de inicializar ===\n");
  int ceros[5] = {0};                  // {0, 0, 0, 0, 0}
  int parcial[5] = {1, 2};             // {1, 2, 0, 0, 0}
  int automatico[] = {7, 8, 9};        // Tamaño = 3 (deducido)

  printf("ceros:      ");
  for (int i = 0; i < 5; i++) printf("%d ", ceros[i]);
  printf("\n");

  printf("parcial:    ");
  for (int i = 0; i < 5; i++) printf("%d ", parcial[i]);
  printf("\n");

  int tam_auto = sizeof(automatico) / sizeof(automatico[0]);
  printf("automatico: ");
  for (int i = 0; i < tam_auto; i++) printf("%d ", automatico[i]);
  printf(" (tamano deducido: %d)\n", tam_auto);

  return 0;
}
