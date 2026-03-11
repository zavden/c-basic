#include <stdio.h>

// Inspeccionar structs con GDB.
// Sesión sugerida:
//   (gdb) break 46
//   (gdb) run
//   (gdb) print est           ← muestra todo el struct
//   (gdb) print est.nombre    ← un campo
//   (gdb) print est.notas[2]  ← elemento del array dentro del struct
//   (gdb) print *grupo@3      ← array de structs (si fuera puntero)
//   (gdb) ptype est           ← ver definición del tipo
//   (gdb) print sizeof(est)   ← tamaño del struct

typedef struct {
  float x, y;
} Vec2;

typedef struct {
  char nombre[30];
  int edad;
  float notas[4];
  Vec2 posicion;
} Estudiante;

void imprimir_estudiante(const Estudiante *e) {
  printf("  %s, %d anos, pos=(%.1f,%.1f)\n",
         e->nombre, e->edad, e->posicion.x, e->posicion.y);
  printf("  Notas: ");
  for (int i = 0; i < 4; i++) printf("%.1f ", e->notas[i]);
  printf("\n");
}

int main() {
  printf("=== Structs en GDB ===\n\n");

  Estudiante est = {
    .nombre = "Ana Garcia",
    .edad = 22,
    .notas = {9.0f, 8.5f, 9.5f, 10.0f},
    .posicion = {3.0f, 7.0f},
  };

  // Breakpoint aquí para inspeccionar
  printf("--- Estudiante ---\n");
  imprimir_estudiante(&est);

  // Array de structs
  Estudiante grupo[] = {
    {"Pedro", 25, {7.0f, 8.0f, 6.5f, 9.0f}, {1.0f, 2.0f}},
    {"Maria", 21, {9.5f, 9.0f, 10.0f, 9.8f}, {5.0f, 3.0f}},
    {"Carlos", 23, {6.0f, 7.5f, 8.0f, 7.0f}, {4.0f, 6.0f}},
  };
  int n = sizeof(grupo) / sizeof(grupo[0]);

  printf("\n--- Grupo ---\n");
  for (int i = 0; i < n; i++) {
    imprimir_estudiante(&grupo[i]);
  }

  // Puntero a struct
  Estudiante *ptr = &est;
  printf("\n--- Via puntero ---\n");
  printf("ptr->nombre = %s\n", ptr->nombre);
  printf("ptr->edad = %d\n", ptr->edad);

  // En GDB:
  // print *ptr          → todo el struct
  // print ptr->notas    → el array de notas
  // print ptr->posicion → el Vec2 anidado

  printf("\nsizeof(Estudiante) = %zu\n", sizeof(Estudiante));
  printf("sizeof(Vec2) = %zu\n", sizeof(Vec2));

  return 0;
}
