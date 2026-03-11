#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Macro para free seguro (libera y anula en una línea)
#define FREE_SAFE(ptr) do { free(ptr); (ptr) = NULL; } while(0)

// Función que reserva y devuelve un array. El LLAMANTE debe liberar.
int *crear_secuencia(int n, int inicio) {
  if (n <= 0) return NULL;

  int *seq = malloc(n * sizeof(int));
  if (seq == NULL) return NULL;

  for (int i = 0; i < n; i++) {
    seq[i] = inicio + i;
  }
  return seq;  // Ownership transferido al llamante
}

// Función con múltiples recursos: usa goto para cleanup centralizado
int procesar(int n) {
  int resultado = -1;  // Error por defecto
  int *datos = NULL;
  int *indices = NULL;
  char *mensaje = NULL;

  // Reservar múltiples bloques
  datos = malloc(n * sizeof(int));
  if (datos == NULL) {
    fprintf(stderr, "Error: no se pudo reservar datos\n");
    goto cleanup;
  }

  indices = calloc(n, sizeof(int));
  if (indices == NULL) {
    fprintf(stderr, "Error: no se pudo reservar indices\n");
    goto cleanup;
  }

  mensaje = malloc(100);
  if (mensaje == NULL) {
    fprintf(stderr, "Error: no se pudo reservar mensaje\n");
    goto cleanup;
  }

  // Usar los recursos
  for (int i = 0; i < n; i++) {
    datos[i] = i * i;
    indices[i] = i;
  }
  snprintf(mensaje, 100, "Procesados %d elementos", n);
  printf("  %s\n", mensaje);

  resultado = 0;  // Éxito

cleanup:
  // free(NULL) es seguro: no necesitamos verificar
  free(datos);
  free(indices);
  free(mensaje);
  return resultado;
}

int main() {
  printf("=== Patron completo: crear_secuencia ===\n");

  // 1. Reservar
  int n = 5;
  int *seq = crear_secuencia(n, 10);

  // 2. Verificar
  if (seq == NULL) {
    printf("Error al crear secuencia\n");
    return 1;
  }

  // 3. Usar
  printf("Secuencia: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", seq[i]);
  }
  printf("\n");

  // 4. Liberar con macro segura
  FREE_SAFE(seq);
  printf("Liberado. seq = %p\n\n", (void *)seq);

  // Patron goto para cleanup centralizado
  printf("=== Patron goto para multiples recursos ===\n");
  int ok = procesar(10);
  printf("Resultado: %s\n\n", ok == 0 ? "exito" : "error");

  // Resumen del patrón IACL
  printf("=== Patron IACL ===\n");
  printf("I - Init:      int *ptr = NULL;\n");
  printf("A - Allocate:  ptr = malloc(...);\n");
  printf("C - Check:     if (ptr == NULL) manejar_error();\n");
  printf("L - Liberate:  free(ptr); ptr = NULL;\n");

  return 0;
}
