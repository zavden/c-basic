// RETO 04: Implementar init/destroy con memoria segura
//
// Este programa tiene structs con el esqueleto de init/destroy,
// pero las funciones están incompletas (marcadas con TODO).
// Tu tarea:
// 1. Completar las funciones init y destroy
// 2. Compilar: gcc -g -O0 -Wall -Wextra -std=c11 04_init_destroy.c -o 04
// 3. Verificar con Valgrind: valgrind --leak-check=full ./04
// 4. Verificar con ASan: gcc -g -O0 -fsanitize=address,undefined ... && ./04
// 5. Ambos deben reportar: 0 errores, 0 leaks
//
// REQUISITOS:
// - Verificar NULL después de cada malloc
// - En destroy: liberar miembros antes del struct
// - En destroy: asignar NULL a punteros liberados

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// === Inventario de un juego ===

typedef struct {
  char *nombre;
  int cantidad;
  float peso;
} Item;

typedef struct {
  Item *items;
  int cantidad;
  int capacidad;
  char *nombre_inventario;
} Inventario;

// TODO: Implementar
int inventario_init(Inventario *inv, const char *nombre, int capacidad) {
  // 1. Copiar nombre (malloc + strcpy)
  // 2. Reservar array de Items (malloc)
  // 3. Inicializar cantidad = 0, capacidad = capacidad
  // 4. Retornar 0 si OK, -1 si falla algún malloc
  // 5. Si falla un malloc intermedio, liberar lo anterior

  // TODO: tu código aquí
  (void)inv; (void)nombre; (void)capacidad;
  return -1;  // Cambiar cuando implementes
}

// TODO: Implementar
void inventario_destroy(Inventario *inv) {
  // 1. Si inv es NULL, retornar
  // 2. Liberar nombre de cada item que tenga nombre malloc'd
  // 3. Liberar array de items
  // 4. Liberar nombre_inventario
  // 5. Poner todos los punteros a NULL

  // TODO: tu código aquí
  (void)inv;
}

// TODO: Implementar
int inventario_agregar(Inventario *inv, const char *nombre, int cantidad, float peso) {
  // 1. Verificar que hay espacio (inv->cantidad < inv->capacidad)
  // 2. Copiar nombre con malloc + strcpy
  // 3. Asignar cantidad y peso
  // 4. Incrementar inv->cantidad
  // 5. Retornar 0 si OK, -1 si falla

  // TODO: tu código aquí
  (void)inv; (void)nombre; (void)cantidad; (void)peso;
  return -1;  // Cambiar cuando implementes
}

void inventario_imprimir(const Inventario *inv) {
  printf("=== %s (%d/%d) ===\n", inv->nombre_inventario,
         inv->cantidad, inv->capacidad);
  for (int i = 0; i < inv->cantidad; i++) {
    printf("  [%d] %s x%d (%.1f kg)\n",
           i, inv->items[i].nombre,
           inv->items[i].cantidad, inv->items[i].peso);
  }
}

int main() {
  printf("=== Patron init/destroy ===\n\n");

  Inventario inv;
  if (inventario_init(&inv, "Mochila del Heroe", 10) != 0) {
    fprintf(stderr, "Error al crear inventario\n");
    return 1;
  }

  inventario_agregar(&inv, "Espada de fuego", 1, 3.5f);
  inventario_agregar(&inv, "Pocion de vida", 5, 0.3f);
  inventario_agregar(&inv, "Escudo de hierro", 1, 5.0f);
  inventario_agregar(&inv, "Flechas", 20, 0.1f);

  inventario_imprimir(&inv);

  inventario_destroy(&inv);

  printf("\nVerifica con:\n");
  printf("  valgrind --leak-check=full ./04\n");
  printf("  → debe decir: 'no leaks are possible'\n");
  return 0;
}
