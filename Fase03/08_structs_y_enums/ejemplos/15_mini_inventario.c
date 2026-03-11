#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Mini-proyecto: sistema de inventario usando structs, enums,
// arrays dinámicos, y todas las buenas prácticas vistas.

typedef enum {
  CAT_ELECTRONICA,
  CAT_ROPA,
  CAT_ALIMENTOS,
  CAT_OTROS,
  CAT_COUNT,
} Categoria;

const char *categoria_nombre(Categoria c) {
  const char *nombres[] = {
    [CAT_ELECTRONICA] = "Electronica",
    [CAT_ROPA]        = "Ropa",
    [CAT_ALIMENTOS]   = "Alimentos",
    [CAT_OTROS]       = "Otros",
  };
  if (c >= 0 && c < CAT_COUNT) return nombres[c];
  return "???";
}

typedef struct {
  int id;
  char nombre[40];
  Categoria categoria;
  float precio;
  int stock;
} Item;

typedef struct {
  Item *items;
  int tamano;
  int capacidad;
  int siguiente_id;
} Inventario;

// --- API del inventario ---

int inventario_init(Inventario *inv, int capacidad) {
  inv->items = malloc(capacidad * sizeof(Item));
  if (inv->items == NULL) return -1;
  inv->tamano = 0;
  inv->capacidad = capacidad;
  inv->siguiente_id = 1;
  return 0;
}

void inventario_free(Inventario *inv) {
  free(inv->items);
  inv->items = NULL;
  inv->tamano = 0;
  inv->capacidad = 0;
}

int inventario_agregar(Inventario *inv, const char *nombre,
                       Categoria cat, float precio, int stock) {
  if (inv->tamano >= inv->capacidad) {
    int nueva_cap = inv->capacidad * 2;
    Item *temp = realloc(inv->items, nueva_cap * sizeof(Item));
    if (temp == NULL) return -1;
    inv->items = temp;
    inv->capacidad = nueva_cap;
  }

  Item *nuevo = &inv->items[inv->tamano];
  nuevo->id = inv->siguiente_id++;
  snprintf(nuevo->nombre, sizeof(nuevo->nombre), "%s", nombre);
  nuevo->categoria = cat;
  nuevo->precio = precio;
  nuevo->stock = stock;
  inv->tamano++;
  return nuevo->id;
}

const Item *inventario_buscar_id(const Inventario *inv, int id) {
  for (int i = 0; i < inv->tamano; i++) {
    if (inv->items[i].id == id) return &inv->items[i];
  }
  return NULL;
}

int inventario_buscar_nombre(const Inventario *inv, const char *nombre) {
  for (int i = 0; i < inv->tamano; i++) {
    if (strstr(inv->items[i].nombre, nombre) != NULL) return i;
  }
  return -1;
}

void inventario_imprimir(const Inventario *inv) {
  printf("  %-4s %-25s %-12s %10s %6s\n",
         "ID", "Nombre", "Categoria", "Precio", "Stock");
  printf("  %-4s %-25s %-12s %10s %6s\n",
         "----", "-------------------------", "------------",
         "----------", "------");
  for (int i = 0; i < inv->tamano; i++) {
    const Item *it = &inv->items[i];
    printf("  %-4d %-25s %-12s %10.2f %6d\n",
           it->id, it->nombre, categoria_nombre(it->categoria),
           it->precio, it->stock);
  }
}

float inventario_valor_total(const Inventario *inv) {
  float total = 0;
  for (int i = 0; i < inv->tamano; i++) {
    total += inv->items[i].precio * inv->items[i].stock;
  }
  return total;
}

void inventario_resumen_categorias(const Inventario *inv) {
  int conteo[CAT_COUNT] = {0};
  float valor[CAT_COUNT] = {0};

  for (int i = 0; i < inv->tamano; i++) {
    Categoria c = inv->items[i].categoria;
    conteo[c]++;
    valor[c] += inv->items[i].precio * inv->items[i].stock;
  }

  printf("  %-12s %6s %12s\n", "Categoria", "Items", "Valor");
  printf("  %-12s %6s %12s\n", "------------", "------", "------------");
  for (int c = 0; c < CAT_COUNT; c++) {
    if (conteo[c] > 0) {
      printf("  %-12s %6d %12.2f\n", categoria_nombre(c), conteo[c], valor[c]);
    }
  }
}

int main() {
  printf("=== Mini Inventario ===\n\n");

  Inventario inv;
  if (inventario_init(&inv, 4) != 0) {
    printf("Error al inicializar.\n");
    return 1;
  }

  // Agregar productos
  inventario_agregar(&inv, "Laptop ASUS 15\"",   CAT_ELECTRONICA, 899.99f, 5);
  inventario_agregar(&inv, "Mouse Logitech",     CAT_ELECTRONICA, 49.99f, 25);
  inventario_agregar(&inv, "Camiseta negra M",   CAT_ROPA,        19.99f, 50);
  inventario_agregar(&inv, "Jeans azul 32",      CAT_ROPA,        45.00f, 20);
  inventario_agregar(&inv, "Cafe molido 500g",   CAT_ALIMENTOS,   12.50f, 40);
  inventario_agregar(&inv, "Teclado mecanico",   CAT_ELECTRONICA, 129.99f, 10);
  inventario_agregar(&inv, "Cable USB-C 2m",     CAT_OTROS,       8.99f,  100);

  printf("--- Catalogo completo ---\n");
  inventario_imprimir(&inv);

  // Buscar
  printf("\n--- Buscar ---\n");
  const Item *encontrado = inventario_buscar_id(&inv, 3);
  if (encontrado != NULL) {
    printf("ID 3: %s ($%.2f)\n", encontrado->nombre, encontrado->precio);
  }

  int idx = inventario_buscar_nombre(&inv, "Cafe");
  if (idx >= 0) {
    printf("Buscar 'Cafe': encontrado en [%d] = %s\n",
           idx, inv.items[idx].nombre);
  }

  // Resumen
  printf("\n--- Resumen por categoria ---\n");
  inventario_resumen_categorias(&inv);

  printf("\n--- Valor total ---\n");
  printf("Valor total del inventario: $%.2f\n", inventario_valor_total(&inv));

  printf("\n--- Estadisticas ---\n");
  printf("Items: %d, Capacidad: %d, Memoria: %zu bytes\n",
         inv.tamano, inv.capacidad,
         (size_t)inv.capacidad * sizeof(Item));

  inventario_free(&inv);
  printf("\nInventario liberado.\n");

  return 0;
}
