#include <stdio.h>
#include <stdlib.h>

// Simula list.append() de Python: un array que crece automáticamente.
// Internamente, Python usa exactamente este algoritmo.

typedef struct {
  int *datos;
  int tamano;      // Elementos actualmente almacenados
  int capacidad;   // Espacio total reservado
} ArrayDinamico;

// Inicializar con capacidad inicial
int array_init(ArrayDinamico *arr, int capacidad_inicial) {
  arr->datos = malloc(capacidad_inicial * sizeof(int));
  if (arr->datos == NULL) return -1;
  arr->tamano = 0;
  arr->capacidad = capacidad_inicial;
  return 0;
}

// Añadir un elemento (como list.append en Python)
int array_append(ArrayDinamico *arr, int valor) {
  // Si no cabe, duplicar capacidad
  if (arr->tamano >= arr->capacidad) {
    int nueva_cap = arr->capacidad * 2;
    int *temp = realloc(arr->datos, nueva_cap * sizeof(int));
    if (temp == NULL) return -1;
    arr->datos = temp;
    arr->capacidad = nueva_cap;
    printf("  [realloc: capacidad %d -> %d]\n", arr->capacidad / 2,
           nueva_cap);
  }
  arr->datos[arr->tamano] = valor;
  arr->tamano++;
  return 0;
}

// Imprimir
void array_print(const ArrayDinamico *arr) {
  printf("  [");
  for (int i = 0; i < arr->tamano; i++) {
    printf("%d", arr->datos[i]);
    if (i < arr->tamano - 1) printf(", ");
  }
  printf("] (tam=%d, cap=%d)\n", arr->tamano, arr->capacidad);
}

// Liberar
void array_free(ArrayDinamico *arr) {
  free(arr->datos);
  arr->datos = NULL;
  arr->tamano = 0;
  arr->capacidad = 0;
}

int main() {
  printf("=== Array dinamico (simula list.append de Python) ===\n\n");

  ArrayDinamico lista;
  if (array_init(&lista, 2) != 0) {
    printf("Error al inicializar\n");
    return 1;
  }

  printf("Estado inicial:\n");
  array_print(&lista);

  // Añadir elementos: el array crece automáticamente
  for (int i = 1; i <= 10; i++) {
    printf("Append(%d):\n", i * 10);
    if (array_append(&lista, i * 10) != 0) {
      printf("Error al añadir\n");
      array_free(&lista);
      return 1;
    }
    array_print(&lista);
  }

  printf("\n=== Estado final ===\n");
  printf("Tamano: %d elementos\n", lista.tamano);
  printf("Capacidad: %d slots\n", lista.capacidad);
  printf("Memoria usada: %zu bytes\n", lista.capacidad * sizeof(int));

  // En Python: lista = []
  //            for i in range(1,11): lista.append(i*10)
  // Python hace EXACTAMENTE lo mismo internamente, pero lo oculta.

  array_free(&lista);
  printf("\nMemoria liberada.\n");

  return 0;
}
