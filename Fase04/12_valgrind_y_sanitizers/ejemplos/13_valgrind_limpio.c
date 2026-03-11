#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Programa CORRECTO: 0 errores, 0 leaks.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 13_valgrind_limpio.c -o 13
//   valgrind --leak-check=full ./13
//
// Valgrind debe reportar:
//   All heap blocks were freed -- no leaks are possible
//   ERROR SUMMARY: 0 errors from 0 contexts

typedef struct {
  char *nombre;
  int *datos;
  int cantidad;
} Registro;

Registro *registro_crear(const char *nombre, int n) {
  Registro *r = malloc(sizeof(Registro));
  if (r == NULL) return NULL;

  r->nombre = malloc(strlen(nombre) + 1);
  if (r->nombre == NULL) {
    free(r);
    return NULL;
  }
  strcpy(r->nombre, nombre);

  r->datos = calloc((size_t)n, sizeof(int));
  if (r->datos == NULL) {
    free(r->nombre);
    free(r);
    return NULL;
  }
  r->cantidad = n;

  return r;
}

void registro_destruir(Registro *r) {
  if (r == NULL) return;
  free(r->nombre);
  r->nombre = NULL;
  free(r->datos);
  r->datos = NULL;
  free(r);
}

void registro_llenar(Registro *r) {
  for (int i = 0; i < r->cantidad; i++) {
    r->datos[i] = (i + 1) * 10;
  }
}

void registro_imprimir(const Registro *r) {
  printf("  %s: [", r->nombre);
  for (int i = 0; i < r->cantidad; i++) {
    if (i > 0) printf(", ");
    printf("%d", r->datos[i]);
  }
  printf("]\n");
}

int main() {
  printf("=== Valgrind limpio: 0 errores ===\n\n");

  // Crear registros
  Registro *r1 = registro_crear("Vertices", 5);
  Registro *r2 = registro_crear("Indices", 3);

  if (r1 == NULL || r2 == NULL) {
    registro_destruir(r1);
    registro_destruir(r2);
    fprintf(stderr, "Error de memoria\n");
    return 1;
  }

  registro_llenar(r1);
  registro_llenar(r2);

  registro_imprimir(r1);
  registro_imprimir(r2);

  // Limpiar: cada malloc tiene su free
  registro_destruir(r1);
  registro_destruir(r2);

  // Verificar con string dinámico
  printf("\n--- String dinamico ---\n");
  char *msg = malloc(50);
  if (msg != NULL) {
    snprintf(msg, 50, "Memoria correctamente gestionada");
    printf("  %s\n", msg);
    free(msg);
    msg = NULL;
  }

  printf("\nEjecuta: valgrind --leak-check=full ./13\n");
  printf("Debe decir: 'no leaks are possible'\n");

  return 0;
}
