#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// malloc/free en Wasm: funcionan sobre la memoria lineal.
//
// Compilar nativo: gcc -Wall -std=c11 07_malloc_en_wasm.c -o 07
// Compilar wasm:   emcc 07_malloc_en_wasm.c -o 07.html
//
// Emscripten implementa malloc/free sobre el ArrayBuffer
// de la memoria lineal. Todo funciona igual que en C nativo.

typedef struct {
  int *datos;
  int cantidad;
  int capacidad;
} ArrayDinamico;

int array_init(ArrayDinamico *a, int cap) {
  a->datos = malloc((size_t)cap * sizeof(int));
  if (a->datos == NULL) return -1;
  a->cantidad = 0;
  a->capacidad = cap;
  return 0;
}

void array_destroy(ArrayDinamico *a) {
  free(a->datos);
  a->datos = NULL;
  a->cantidad = 0;
  a->capacidad = 0;
}

int array_push(ArrayDinamico *a, int valor) {
  if (a->cantidad >= a->capacidad) {
    int nueva_cap = a->capacidad * 2;
    int *nuevo = realloc(a->datos, (size_t)nueva_cap * sizeof(int));
    if (nuevo == NULL) return -1;
    a->datos = nuevo;
    a->capacidad = nueva_cap;
    printf("  [realloc: cap %d → %d]\n", a->capacidad / 2, nueva_cap);
  }
  a->datos[a->cantidad] = valor;
  a->cantidad++;
  return 0;
}

void array_print(const ArrayDinamico *a) {
  printf("  [cap=%d, cant=%d]: ", a->capacidad, a->cantidad);
  for (int i = 0; i < a->cantidad; i++) {
    printf("%d ", a->datos[i]);
  }
  printf("\n");
}

int main() {
  printf("=== malloc/free en WebAssembly ===\n\n");

  // Array dinámico con crecimiento
  ArrayDinamico arr;
  if (array_init(&arr, 4) != 0) {
    fprintf(stderr, "Error de memoria\n");
    return 1;
  }

  for (int i = 0; i < 12; i++) {
    array_push(&arr, (i + 1) * 10);
  }

  printf("\nArray final:\n");
  array_print(&arr);

  // String dinámico
  printf("\n--- String dinamico ---\n");
  const char *partes[] = {"Hola", " ", "desde", " ", "Wasm", "!"};
  int n_partes = 6;

  size_t total = 1;
  for (int i = 0; i < n_partes; i++) total += strlen(partes[i]);

  char *msg = malloc(total);
  if (msg != NULL) {
    msg[0] = '\0';
    for (int i = 0; i < n_partes; i++) strcat(msg, partes[i]);
    printf("  Mensaje: \"%s\" (%zu bytes)\n", msg, total);
    free(msg);
  }

  array_destroy(&arr);

  printf("\nmalloc, realloc, free: todo funciona en Wasm.\n");
  return 0;
}
