#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Memory leak en structs con miembros dinámicos.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 11_leak_en_struct.c -o 11
//   valgrind --leak-check=full ./11
//
// Valgrind reportará leaks indirectos: la memoria de los miembros
// se pierde cuando el struct se pierde.

typedef struct {
  char *nombre;     // malloc'd
  float *notas;     // malloc'd
  int num_notas;
} Estudiante;

Estudiante *estudiante_crear(const char *nombre, int num_notas) {
  Estudiante *e = malloc(sizeof(Estudiante));
  if (e == NULL) return NULL;

  e->nombre = malloc(strlen(nombre) + 1);
  if (e->nombre == NULL) { free(e); return NULL; }
  strcpy(e->nombre, nombre);

  e->notas = malloc((size_t)num_notas * sizeof(float));
  if (e->notas == NULL) { free(e->nombre); free(e); return NULL; }
  e->num_notas = num_notas;

  return e;
}

// BUG: solo libera el struct, no sus miembros
void estudiante_destruir_buggy(Estudiante *e) {
  free(e);  // nombre y notas quedan sin liberar → leak
}

// CORRECTO: liberar miembros antes del struct
void estudiante_destruir(Estudiante *e) {
  if (e == NULL) return;
  free(e->nombre);
  free(e->notas);
  free(e);
}

void estudiante_imprimir(const Estudiante *e) {
  printf("  %s: ", e->nombre);
  for (int i = 0; i < e->num_notas; i++) {
    printf("%.1f ", e->notas[i]);
  }
  printf("\n");
}

int main() {
  printf("=== Leak en structs ===\n\n");

  // Caso 1: leak (destrucción incorrecta)
  printf("--- Con leak ---\n");
  Estudiante *ana = estudiante_crear("Ana Garcia", 3);
  if (ana != NULL) {
    ana->notas[0] = 9.0f;
    ana->notas[1] = 8.5f;
    ana->notas[2] = 10.0f;
    estudiante_imprimir(ana);
    estudiante_destruir_buggy(ana);  // BUG: leak de nombre y notas
  }

  // Caso 2: correcto (destrucción completa)
  printf("\n--- Sin leak ---\n");
  Estudiante *pedro = estudiante_crear("Pedro Lopez", 2);
  if (pedro != NULL) {
    pedro->notas[0] = 7.5f;
    pedro->notas[1] = 8.0f;
    estudiante_imprimir(pedro);
    estudiante_destruir(pedro);  // Correcto: libera todo
  }

  printf("\nValgrind mostrara leaks de 'Ana Garcia'.\n");
  return 0;
}

// REGLA: si un struct tiene miembros malloc'd,
// la función destroy debe liberar TODOS los miembros
// antes de liberar el struct.
