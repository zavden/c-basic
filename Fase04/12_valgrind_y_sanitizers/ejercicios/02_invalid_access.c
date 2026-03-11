// RETO 02: Detectar accesos inválidos con Valgrind y ASan
//
// Este programa tiene 3 ERRORES de acceso a memoria. Tu tarea:
// 1. Compilar SIN sanitizers y ejecutar con Valgrind:
//    gcc -g -O0 -std=c11 02_invalid_access.c -o 02
//    valgrind ./02
// 2. Compilar CON ASan y ejecutar:
//    gcc -g -O0 -fsanitize=address -std=c11 02_invalid_access.c -o 02_san
//    ./02_san
// 3. Comparar los reportes de Valgrind y ASan
// 4. Corregir los 3 errores
//
// PISTAS:
// - Un error es heap overflow
// - Un error es use-after-free
// - Un error es lectura fuera de límites

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *titulo;
  int *valores;
  int cantidad;
} Dataset;

Dataset *dataset_crear(const char *titulo, int n) {
  Dataset *d = malloc(sizeof(Dataset));
  if (d == NULL) return NULL;

  d->titulo = malloc(strlen(titulo) + 1);
  if (d->titulo == NULL) { free(d); return NULL; }
  strcpy(d->titulo, titulo);

  d->valores = malloc((size_t)n * sizeof(int));
  if (d->valores == NULL) { free(d->titulo); free(d); return NULL; }
  d->cantidad = n;

  return d;
}

void dataset_destruir(Dataset *d) {
  if (d == NULL) return;
  free(d->titulo);
  free(d->valores);
  free(d);
}

// BUG 1: escribe más allá del array
void dataset_llenar(Dataset *d) {
  for (int i = 0; i <= d->cantidad; i++) {  // <= debería ser <
    d->valores[i] = (i + 1) * 10;
  }
}

// BUG 2: lee fuera de límites
int dataset_ultimo(Dataset *d) {
  return d->valores[d->cantidad];  // Debería ser d->cantidad - 1
}

int main() {
  printf("=== Accesos invalidos ===\n\n");

  Dataset *ds = dataset_crear("Temperaturas", 5);
  if (ds == NULL) return 1;

  // BUG 1: escribe valores[5] (fuera de límites)
  dataset_llenar(ds);

  printf("Dataset: %s\n", ds->titulo);
  printf("Valores: ");
  for (int i = 0; i < ds->cantidad; i++) {
    printf("%d ", ds->valores[i]);
  }
  printf("\n");

  // BUG 2: lee valores[5] (fuera de límites)
  printf("Ultimo: %d\n", dataset_ultimo(ds));

  // BUG 3: use after free
  dataset_destruir(ds);
  printf("Titulo despues de destruir: %s\n", ds->titulo);  // Use after free!

  return 0;
}

// TODO: Correcciones:
// Bug 1: ___
// Bug 2: ___
// Bug 3: ___
//
// PREGUNTA EXTRA: ¿Qué error detecta ASan que Valgrind no?
// Respuesta: ___
