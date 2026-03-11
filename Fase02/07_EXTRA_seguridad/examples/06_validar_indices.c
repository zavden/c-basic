#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Acceso seguro a arrays: SIEMPRE verificar índices antes de usarlos.

int acceso_seguro(const int *arr, int tamano, int indice, int *resultado) {
  if (arr == NULL) {
    printf("  Error: puntero NULL.\n");
    return -1;
  }
  if (indice < 0 || indice >= tamano) {
    printf("  Error: indice %d fuera de rango [0, %d).\n", indice, tamano);
    return -1;
  }
  *resultado = arr[indice];
  return 0;
}

void escritura_segura(int *arr, int tamano, int indice, int valor) {
  if (arr == NULL) {
    printf("  Error: puntero NULL.\n");
    return;
  }
  if (indice < 0 || indice >= tamano) {
    printf("  Error: indice %d fuera de rango [0, %d). No se escribe.\n",
           indice, tamano);
    return;
  }
  arr[indice] = valor;
  printf("  arr[%d] = %d (escrito correctamente)\n", indice, valor);
}

int main() {
  printf("=== Validacion de indices ===\n\n");

  int datos[] = {10, 20, 30, 40, 50};
  int n = sizeof(datos) / sizeof(datos[0]);

  // Accesos válidos
  printf("--- Accesos validos ---\n");
  for (int i = 0; i < n; i++) {
    int val;
    if (acceso_seguro(datos, n, i, &val) == 0) {
      printf("  datos[%d] = %d\n", i, val);
    }
  }

  // Accesos inválidos (sin verificación = crash o corrupción)
  printf("\n--- Accesos invalidos (detectados y rechazados) ---\n");
  int val;
  acceso_seguro(datos, n, -1, &val);
  acceso_seguro(datos, n, 5, &val);
  acceso_seguro(datos, n, 100, &val);
  acceso_seguro(NULL, n, 0, &val);

  // Escritura segura
  printf("\n--- Escritura segura ---\n");
  escritura_segura(datos, n, 2, 999);    // OK
  escritura_segura(datos, n, -1, 999);   // Rechazado
  escritura_segura(datos, n, 10, 999);   // Rechazado

  // Peligro del índice negativo
  printf("\n--- Peligro del indice negativo ---\n");
  printf("  En C, arr[-1] accede a la memoria ANTES del array.\n");
  printf("  No da error: simplemente lee/escribe basura.\n");
  printf("  Un atacante puede usar esto para leer datos sensibles\n");
  printf("  o sobrescribir variables vecinas.\n");

  // Patrón con arrays dinámicos
  printf("\n--- Patron con arrays dinamicos ---\n");
  int tam = 10;
  int *dinamico = malloc(tam * sizeof(int));
  if (dinamico == NULL) return 1;

  for (int i = 0; i < tam; i++) {
    dinamico[i] = i * 100;
  }

  // Simular índice del usuario
  int indices_test[] = {0, 5, 9, 10, -1};
  for (int t = 0; t < 5; t++) {
    int resultado;
    printf("  dinamico[%d]: ", indices_test[t]);
    if (acceso_seguro(dinamico, tam, indices_test[t], &resultado) == 0) {
      printf("  = %d\n", resultado);
    }
  }

  free(dinamico);

  printf("\n=== Regla ===\n");
  printf("SIEMPRE verifica: 0 <= indice < tamano\n");
  printf("ANTES de acceder a arr[indice].\n");

  return 0;
}
