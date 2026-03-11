#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Toda función que recibe un puntero debería verificar NULL.
// Toda función que devuelve un puntero puede devolver NULL.

// Patrón: función defensiva con verificación de NULL
int sumar_array(const int *arr, int n) {
  // Verificar argumentos
  if (arr == NULL) {
    fprintf(stderr, "sumar_array: puntero NULL\n");
    return 0;
  }
  if (n <= 0) {
    fprintf(stderr, "sumar_array: tamano invalido (%d)\n", n);
    return 0;
  }

  int suma = 0;
  for (int i = 0; i < n; i++) {
    suma += arr[i];
  }
  return suma;
}

// Patrón: función que puede fallar devuelve NULL
char *duplicar_string(const char *src) {
  if (src == NULL) return NULL;

  size_t len = strlen(src) + 1;
  char *copia = malloc(len);
  if (copia == NULL) return NULL;  // malloc falló

  memcpy(copia, src, len);
  return copia;  // El llamante debe hacer free
}

int main() {
  printf("=== Patron NULL check ===\n\n");

  // 1. Verificar retorno de malloc
  printf("--- 1. Verificar malloc ---\n");
  int *datos = malloc(10 * sizeof(int));
  if (datos == NULL) {
    fprintf(stderr, "Error: sin memoria\n");
    return 1;
  }
  printf("  malloc exitoso: %p\n", (void *)datos);

  for (int i = 0; i < 10; i++) datos[i] = i + 1;

  // 2. Verificar argumentos de funciones
  printf("\n--- 2. Verificar argumentos ---\n");
  printf("  sumar_array(datos, 10) = %d\n", sumar_array(datos, 10));
  printf("  sumar_array(NULL, 10) = ");
  sumar_array(NULL, 10);  // Imprime error, retorna 0
  printf("  sumar_array(datos, -1) = ");
  sumar_array(datos, -1);  // Imprime error, retorna 0

  // 3. Verificar retorno de funciones que pueden fallar
  printf("\n--- 3. Verificar retorno ---\n");
  char *copia = duplicar_string("Hola mundo");
  if (copia != NULL) {
    printf("  Copia: \"%s\"\n", copia);
    free(copia);
  }

  char *nada = duplicar_string(NULL);
  printf("  duplicar_string(NULL) = %p (correcto: NULL)\n", (void *)nada);

  // 4. Verificar retorno de fopen
  printf("\n--- 4. Verificar fopen ---\n");
  FILE *fp = fopen("/archivo/que/no/existe.txt", "r");
  if (fp == NULL) {
    printf("  fopen fallo (esperado). Sin crash.\n");
    // perror("  fopen");  // Imprime mensaje de error del sistema
  } else {
    fclose(fp);
  }

  // 5. Patrón completo
  printf("\n--- 5. Patron completo ---\n");
  printf("  1. Verificar TODOS los punteros recibidos como argumento.\n");
  printf("  2. Verificar TODOS los retornos de malloc/calloc/realloc.\n");
  printf("  3. Verificar TODOS los retornos de fopen.\n");
  printf("  4. Verificar retornos de cualquier funcion que pueda fallar.\n");
  printf("  5. Despues de free: ptr = NULL.\n");

  free(datos);
  datos = NULL;

  return 0;
}
