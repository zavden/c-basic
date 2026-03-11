#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Patrón init/destroy para memoria segura.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 14_patron_init_destroy.c -o 14
//   valgrind --leak-check=full ./14
//
// Debe reportar: 0 errors, 0 leaks.

// === Array dinámico con init/destroy ===

typedef struct {
  int *datos;
  int cantidad;
  int capacidad;
} ArrayDinamico;

int array_init(ArrayDinamico *a, int capacidad) {
  a->datos = malloc((size_t)capacidad * sizeof(int));
  if (a->datos == NULL) return -1;
  a->cantidad = 0;
  a->capacidad = capacidad;
  return 0;
}

void array_destroy(ArrayDinamico *a) {
  free(a->datos);
  a->datos = NULL;
  a->cantidad = 0;
  a->capacidad = 0;
}

int array_agregar(ArrayDinamico *a, int valor) {
  if (a->cantidad >= a->capacidad) {
    // Redimensionar: duplicar capacidad
    int nueva_cap = a->capacidad * 2;
    int *nuevo = realloc(a->datos, (size_t)nueva_cap * sizeof(int));
    if (nuevo == NULL) return -1;
    a->datos = nuevo;
    a->capacidad = nueva_cap;
  }
  a->datos[a->cantidad] = valor;
  a->cantidad++;
  return 0;
}

void array_imprimir(const ArrayDinamico *a) {
  printf("  [cap=%d, cant=%d]: ", a->capacidad, a->cantidad);
  for (int i = 0; i < a->cantidad; i++) {
    printf("%d ", a->datos[i]);
  }
  printf("\n");
}

// === String builder con init/destroy ===

typedef struct {
  char *buffer;
  int longitud;
  int capacidad;
} StringBuilder;

int sb_init(StringBuilder *sb, int capacidad) {
  sb->buffer = malloc((size_t)capacidad);
  if (sb->buffer == NULL) return -1;
  sb->buffer[0] = '\0';
  sb->longitud = 0;
  sb->capacidad = capacidad;
  return 0;
}

void sb_destroy(StringBuilder *sb) {
  free(sb->buffer);
  sb->buffer = NULL;
  sb->longitud = 0;
  sb->capacidad = 0;
}

int sb_append(StringBuilder *sb, const char *texto) {
  int len = (int)strlen(texto);
  while (sb->longitud + len + 1 > sb->capacidad) {
    int nueva_cap = sb->capacidad * 2;
    char *nuevo = realloc(sb->buffer, (size_t)nueva_cap);
    if (nuevo == NULL) return -1;
    sb->buffer = nuevo;
    sb->capacidad = nueva_cap;
  }
  strcpy(sb->buffer + sb->longitud, texto);
  sb->longitud += len;
  return 0;
}

int main() {
  printf("=== Patron init/destroy ===\n\n");

  // Array dinámico
  printf("--- ArrayDinamico ---\n");
  ArrayDinamico arr;
  if (array_init(&arr, 4) != 0) return 1;

  for (int i = 0; i < 10; i++) {
    array_agregar(&arr, i * 10);
  }
  array_imprimir(&arr);
  array_destroy(&arr);  // Siempre parear con init

  // StringBuilder
  printf("\n--- StringBuilder ---\n");
  StringBuilder sb;
  if (sb_init(&sb, 16) != 0) return 1;

  sb_append(&sb, "Hola ");
  sb_append(&sb, "desde ");
  sb_append(&sb, "un StringBuilder ");
  sb_append(&sb, "en C!");

  printf("  Resultado: \"%s\"\n", sb.buffer);
  printf("  Longitud: %d, Capacidad: %d\n", sb.longitud, sb.capacidad);
  sb_destroy(&sb);  // Siempre parear con init

  printf("\nValgrind debe reportar: 0 errors, 0 leaks.\n");
  return 0;
}
