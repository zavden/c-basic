#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Programa completo con múltiples errores para practicar
// el flujo profesional: ASan → UBSan → Valgrind → GDB.
//
// Tiene 5 BUGS:
//   Bug 1: Memory leak (struct no destruido)
//   Bug 2: Invalid write (off-by-one en array)
//   Bug 3: Use of uninitialized value
//   Bug 4: Integer overflow (suma acumulada)
//   Bug 5: Use after free
//
// Verificar con:
//   gcc -g -O0 -fsanitize=address,undefined -std=c11 15_flujo_completo.c -o 15 -lm
//   ./15
// Y luego sin sanitizers:
//   gcc -g -O0 -std=c11 15_flujo_completo.c -o 15_v -lm
//   valgrind --leak-check=full --track-origins=yes ./15_v

typedef struct {
  char nombre[30];
  float x, y, z;
} Vertice;

typedef struct {
  Vertice *vertices;
  int cantidad;
  int capacidad;
} Mesh;

Mesh *mesh_crear(int capacidad) {
  Mesh *m = malloc(sizeof(Mesh));
  if (m == NULL) return NULL;
  m->vertices = malloc((size_t)capacidad * sizeof(Vertice));
  if (m->vertices == NULL) { free(m); return NULL; }
  m->cantidad = 0;
  m->capacidad = capacidad;
  return m;
}

void mesh_destruir(Mesh *m) {
  if (m == NULL) return;
  free(m->vertices);
  m->vertices = NULL;
  free(m);
}

int mesh_agregar(Mesh *m, const char *nombre, float x, float y, float z) {
  if (m->cantidad >= m->capacidad) return -1;
  Vertice *v = &m->vertices[m->cantidad];
  strncpy(v->nombre, nombre, 29);
  v->nombre[29] = '\0';
  v->x = x;
  v->y = y;
  v->z = z;
  m->cantidad++;
  return 0;
}

float mesh_distancia_total(Mesh *m) {
  float total = 0;
  for (int i = 0; i < m->cantidad - 1; i++) {
    float dx = m->vertices[i + 1].x - m->vertices[i].x;
    float dy = m->vertices[i + 1].y - m->vertices[i].y;
    float dz = m->vertices[i + 1].z - m->vertices[i].z;
    total += sqrtf(dx * dx + dy * dy + dz * dz);
  }
  return total;
}

void mesh_imprimir(const Mesh *m) {
  for (int i = 0; i < m->cantidad; i++) {
    printf("  [%d] %s: (%.1f, %.1f, %.1f)\n",
           i, m->vertices[i].nombre,
           m->vertices[i].x, m->vertices[i].y, m->vertices[i].z);
  }
}

int main() {
  printf("=== Flujo completo de depuracion ===\n\n");

  // Crear mesh
  Mesh *mesh = mesh_crear(4);
  if (mesh == NULL) return 1;

  mesh_agregar(mesh, "Origen", 0.0f, 0.0f, 0.0f);
  mesh_agregar(mesh, "Frente", 1.0f, 0.0f, 0.0f);
  mesh_agregar(mesh, "Arriba", 1.0f, 1.0f, 0.0f);
  mesh_agregar(mesh, "Diagonal", 1.0f, 1.0f, 1.0f);

  printf("--- Mesh ---\n");
  mesh_imprimir(mesh);
  printf("Distancia total: %.4f\n", mesh_distancia_total(mesh));

  // BUG 1: crear otro mesh y no destruirlo
  Mesh *temp = mesh_crear(2);
  mesh_agregar(temp, "Temp1", 0, 0, 0);
  mesh_agregar(temp, "Temp2", 1, 1, 1);
  printf("\nMesh temporal creado (%d vertices).\n", temp->cantidad);
  // Falta: mesh_destruir(temp);

  // BUG 2: off-by-one (escribir en vertices[capacidad])
  printf("\n--- Off-by-one ---\n");
  int buffer[5];
  for (int i = 0; i <= 5; i++) {  // BUG: <= debería ser <
    buffer[i] = i * 100;
  }
  printf("buffer[4] = %d\n", buffer[4]);

  // BUG 3: variable no inicializada
  int resultado;
  // resultado no se asigna en todos los casos
  if (mesh->cantidad > 10) {
    resultado = 1;
  }
  // BUG: resultado puede no estar inicializado
  printf("resultado = %d\n", resultado);

  // BUG 4: integer overflow potencial
  printf("\n--- Suma acumulada ---\n");
  int suma = 0;
  for (int i = 1; i <= 100000; i++) {
    suma += i * i;  // i*i puede hacer overflow para i grande
  }
  printf("Suma de cuadrados 1..100000 = %d\n", suma);

  // Destruir mesh principal
  mesh_destruir(mesh);

  // BUG 5: use after free
  // printf("Mesh destruido, cantidad = %d\n", mesh->cantidad);
  // DESCOMENTAR la línea anterior para ver use-after-free

  // BUG 1: temp nunca se destruyó → memory leak

  printf("\n=== Fin ===\n");
  printf("Usa ASan+UBSan y Valgrind para encontrar los 5 bugs.\n");
  return 0;
}

// CORRECCIONES:
// Bug 1: mesh_destruir(temp) antes de terminar
// Bug 2: for (int i = 0; i < 5; i++)
// Bug 3: int resultado = 0;  (siempre inicializar)
// Bug 4: usar long: long suma = 0; suma += (long)i * i;
// Bug 5: no acceder a mesh después de mesh_destruir
