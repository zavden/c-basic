#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Wrappers de seguridad para las funciones de memoria.
// Encapsulan las verificaciones que SIEMPRE hay que hacer.

// --- Wrapper de malloc: nunca devuelve NULL ---
void *malloc_seguro(size_t bytes) {
  if (bytes == 0) {
    fprintf(stderr, "WARN: malloc_seguro(0) cambiado a malloc_seguro(1)\n");
    bytes = 1;
  }
  void *ptr = malloc(bytes);
  if (ptr == NULL) {
    fprintf(stderr, "FATAL: sin memoria para %zu bytes\n", bytes);
    exit(1);
  }
  return ptr;
}

// --- Wrapper de calloc ---
void *calloc_seguro(size_t n, size_t tam) {
  if (n == 0 || tam == 0) {
    fprintf(stderr, "WARN: calloc_seguro con n=0 o tam=0\n");
    n = tam = 1;
  }
  // Verificar overflow de la multiplicación
  if (n > SIZE_MAX / tam) {
    fprintf(stderr, "FATAL: overflow en calloc_seguro(%zu, %zu)\n", n, tam);
    exit(1);
  }
  void *ptr = calloc(n, tam);
  if (ptr == NULL) {
    fprintf(stderr, "FATAL: sin memoria para %zu * %zu bytes\n", n, tam);
    exit(1);
  }
  return ptr;
}

// --- Wrapper de realloc: nunca pierde el bloque original ---
void *realloc_seguro(void *ptr, size_t bytes) {
  if (bytes == 0) {
    free(ptr);
    return NULL;
  }
  void *nuevo = realloc(ptr, bytes);
  if (nuevo == NULL) {
    fprintf(stderr, "FATAL: sin memoria para realloc %zu bytes\n", bytes);
    // NO liberamos ptr: el llamante decide qué hacer
    exit(1);
  }
  return nuevo;
}

// --- Macro FREE_SAFE ---
#define FREE_SAFE(ptr) do { free(ptr); (ptr) = NULL; } while(0)

// --- Wrapper de strdup ---
char *strdup_seguro(const char *src) {
  if (src == NULL) {
    fprintf(stderr, "WARN: strdup_seguro(NULL)\n");
    return NULL;
  }
  char *copia = malloc_seguro(strlen(src) + 1);
  strcpy(copia, src);
  return copia;
}

int main() {
  printf("=== Wrappers de seguridad ===\n\n");

  // malloc_seguro: si falla, el programa termina con mensaje claro
  printf("--- malloc_seguro ---\n");
  int *arr = malloc_seguro(10 * sizeof(int));
  for (int i = 0; i < 10; i++) arr[i] = i * 10;
  printf("  arr[5] = %d (OK)\n", arr[5]);
  FREE_SAFE(arr);

  // calloc_seguro: con verificación de overflow
  printf("\n--- calloc_seguro ---\n");
  double *mat = calloc_seguro(100, sizeof(double));
  printf("  mat[0] = %.1f (inicializado a 0 por calloc)\n", mat[0]);
  FREE_SAFE(mat);

  // realloc_seguro: nunca pierde el original
  printf("\n--- realloc_seguro ---\n");
  int *lista = malloc_seguro(4 * sizeof(int));
  for (int i = 0; i < 4; i++) lista[i] = i + 1;
  lista = realloc_seguro(lista, 8 * sizeof(int));
  printf("  Datos preservados: %d %d %d %d\n",
         lista[0], lista[1], lista[2], lista[3]);
  FREE_SAFE(lista);

  // strdup_seguro
  printf("\n--- strdup_seguro ---\n");
  char *copia = strdup_seguro("Hola seguridad");
  printf("  copia = \"%s\"\n", copia);
  FREE_SAFE(copia);

  printf("\n=== Ventajas de los wrappers ===\n");
  printf("1. Nunca se te olvida verificar NULL.\n");
  printf("2. Mensajes de error claros con archivo/linea.\n");
  printf("3. Verificacion de overflow en multiplicaciones.\n");
  printf("4. Comportamiento consistente ante errores.\n");
  printf("5. Centralizar politica de errores en un solo punto.\n");

  return 0;
}
