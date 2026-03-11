#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *nombre;  // Puntero: el string se almacena aparte (en el heap)
  int edad;
  float promedio;
} Estudiante;

// Constructor: reserva el struct y copia el nombre
Estudiante *estudiante_crear(const char *nombre, int edad, float promedio) {
  Estudiante *e = malloc(sizeof(Estudiante));
  if (e == NULL) return NULL;

  e->nombre = malloc(strlen(nombre) + 1);
  if (e->nombre == NULL) {
    free(e);
    return NULL;
  }
  strcpy(e->nombre, nombre);
  e->edad = edad;
  e->promedio = promedio;

  return e;
}

// Destructor: libera todo (nombre primero, luego el struct)
void estudiante_destruir(Estudiante *e) {
  if (e == NULL) return;
  free(e->nombre);  // Liberar el string primero
  free(e);           // Luego el struct
}

void estudiante_imprimir(const Estudiante *e) {
  if (e == NULL) {
    printf("  (NULL)\n");
    return;
  }
  printf("  %s, %d anos, promedio %.2f\n", e->nombre, e->edad, e->promedio);
}

int main() {
  printf("=== Struct en el heap ===\n\n");

  // 1. Struct simple en el heap
  printf("--- 1. malloc de un struct ---\n");
  Estudiante *e1 = estudiante_crear("Ana Garcia", 22, 9.1f);
  if (e1 == NULL) return 1;
  estudiante_imprimir(e1);

  // Acceso: siempre con ->
  printf("  e1->nombre = %s\n", e1->nombre);
  printf("  e1->edad = %d\n\n", e1->edad);

  // 2. Array dinámico de structs
  printf("--- 2. Array dinamico de structs ---\n");
  int n = 3;
  Estudiante *grupo = malloc(n * sizeof(Estudiante));
  if (grupo == NULL) {
    estudiante_destruir(e1);
    return 1;
  }

  // Llenar (estos tienen nombre como array fijo simulado con strdup)
  const char *nombres[] = {"Pedro", "Maria", "Carlos"};
  float promedios[] = {8.5f, 9.3f, 7.8f};

  for (int i = 0; i < n; i++) {
    grupo[i].nombre = malloc(strlen(nombres[i]) + 1);
    if (grupo[i].nombre == NULL) {
      // Cleanup parcial
      for (int j = 0; j < i; j++) free(grupo[j].nombre);
      free(grupo);
      estudiante_destruir(e1);
      return 1;
    }
    strcpy(grupo[i].nombre, nombres[i]);
    grupo[i].edad = 20 + i;
    grupo[i].promedio = promedios[i];
  }

  printf("Grupo (%d estudiantes):\n", n);
  for (int i = 0; i < n; i++) {
    estudiante_imprimir(&grupo[i]);
  }

  // 3. Struct con puntero vs struct con array
  printf("\n--- 3. char* vs char[] en structs ---\n");
  printf("  struct con char nombre[50]:  sizeof = %zu (fijo)\n",
         sizeof(struct { char nombre[50]; int edad; }));
  printf("  struct con char *nombre:     sizeof = %zu (solo puntero)\n",
         sizeof(Estudiante));
  printf("  char[] incluye el string dentro del struct.\n");
  printf("  char* requiere malloc separado pero usa espacio exacto.\n");

  // Liberar todo
  printf("\n--- Liberar ---\n");
  estudiante_destruir(e1);
  printf("  e1 liberado.\n");

  for (int i = 0; i < n; i++) {
    free(grupo[i].nombre);
  }
  free(grupo);
  printf("  grupo liberado (%d nombres + array).\n", n);

  printf("\n=== Regla de liberacion ===\n");
  printf("Liberar en orden INVERSO a la reserva:\n");
  printf("  1. Liberar los campos que son punteros (nombre, etc.)\n");
  printf("  2. Liberar el struct en si\n");

  return 0;
}
