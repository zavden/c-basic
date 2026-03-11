#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Lista dinámica de structs: combina arrays dinámicos (realloc)
// con structs. Patrón fundamental en C.

typedef struct {
  char nombre[30];
  float precio;
} Producto;

typedef struct {
  Producto *items;
  int tamano;
  int capacidad;
} Catalogo;

int catalogo_init(Catalogo *c, int capacidad_inicial) {
  c->items = malloc(capacidad_inicial * sizeof(Producto));
  if (c->items == NULL) return -1;
  c->tamano = 0;
  c->capacidad = capacidad_inicial;
  return 0;
}

int catalogo_agregar(Catalogo *c, const char *nombre, float precio) {
  // Si está lleno, duplicar capacidad
  if (c->tamano >= c->capacidad) {
    int nueva_cap = c->capacidad * 2;
    Producto *temp = realloc(c->items, nueva_cap * sizeof(Producto));
    if (temp == NULL) return -1;
    c->items = temp;
    c->capacidad = nueva_cap;
    printf("  [realloc: %d -> %d]\n", c->capacidad / 2, nueva_cap);
  }

  snprintf(c->items[c->tamano].nombre,
           sizeof(c->items[c->tamano].nombre), "%s", nombre);
  c->items[c->tamano].precio = precio;
  c->tamano++;
  return 0;
}

void catalogo_imprimir(const Catalogo *c) {
  for (int i = 0; i < c->tamano; i++) {
    printf("  [%d] %-20s $%.2f\n", i, c->items[i].nombre, c->items[i].precio);
  }
  printf("  (%d/%d slots usados)\n", c->tamano, c->capacidad);
}

int catalogo_buscar(const Catalogo *c, const char *nombre) {
  for (int i = 0; i < c->tamano; i++) {
    if (strcmp(c->items[i].nombre, nombre) == 0) return i;
  }
  return -1;
}

void catalogo_free(Catalogo *c) {
  free(c->items);
  c->items = NULL;
  c->tamano = 0;
  c->capacidad = 0;
}

int main() {
  printf("=== Lista dinamica de structs ===\n\n");

  Catalogo tienda;
  if (catalogo_init(&tienda, 2) != 0) {
    printf("Error al inicializar\n");
    return 1;
  }

  // Agregar productos (la lista crece automáticamente)
  printf("Agregando productos:\n");
  catalogo_agregar(&tienda, "Teclado", 89.99f);
  catalogo_agregar(&tienda, "Mouse", 49.50f);
  catalogo_agregar(&tienda, "Monitor", 299.00f);
  catalogo_agregar(&tienda, "Webcam", 65.00f);
  catalogo_agregar(&tienda, "Auriculares", 120.00f);

  printf("\nCatalogo:\n");
  catalogo_imprimir(&tienda);

  // Buscar
  printf("\nBuscar 'Monitor': ");
  int idx = catalogo_buscar(&tienda, "Monitor");
  if (idx >= 0) {
    printf("encontrado en [%d], $%.2f\n", idx, tienda.items[idx].precio);
  }

  // Memoria
  printf("\n=== Memoria ===\n");
  printf("sizeof(Producto) = %zu\n", sizeof(Producto));
  printf("Productos: %d\n", tienda.tamano);
  printf("Capacidad: %d slots\n", tienda.capacidad);
  printf("Memoria usada: %zu bytes\n",
         (size_t)tienda.capacidad * sizeof(Producto));

  catalogo_free(&tienda);
  printf("Catalogo liberado.\n");

  return 0;
}
