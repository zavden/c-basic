#include <stdio.h>
#include <string.h>

typedef struct {
  char nombre[30];
  float precio;
  int stock;
} Producto;

void imprimir_producto(const Producto *p) {
  printf("  %-20s $%8.2f  stock: %d\n", p->nombre, p->precio, p->stock);
}

void imprimir_catalogo(const Producto *catalogo, int n) {
  printf("  %-20s %10s  %s\n", "Nombre", "Precio", "Stock");
  printf("  %-20s %10s  %s\n", "------", "------", "-----");
  for (int i = 0; i < n; i++) {
    imprimir_producto(&catalogo[i]);
  }
}

int buscar_producto(const Producto *catalogo, int n, const char *nombre) {
  for (int i = 0; i < n; i++) {
    if (strcmp(catalogo[i].nombre, nombre) == 0) {
      return i;
    }
  }
  return -1;  // No encontrado
}

float valor_total_inventario(const Producto *catalogo, int n) {
  float total = 0;
  for (int i = 0; i < n; i++) {
    total += catalogo[i].precio * catalogo[i].stock;
  }
  return total;
}

int main() {
  printf("=== Array de structs ===\n\n");

  // Inicializar array de structs con designated initializers
  Producto catalogo[] = {
    {.nombre = "Teclado mecanico", .precio = 89.99f, .stock = 15},
    {.nombre = "Mouse gaming",     .precio = 49.50f, .stock = 30},
    {.nombre = "Monitor 27\"",     .precio = 299.00f, .stock = 8},
    {.nombre = "Webcam HD",        .precio = 65.00f, .stock = 22},
    {.nombre = "Auriculares",      .precio = 120.00f, .stock = 12},
  };
  int n = sizeof(catalogo) / sizeof(catalogo[0]);

  printf("Catalogo (%d productos):\n", n);
  imprimir_catalogo(catalogo, n);

  // Buscar un producto
  printf("\n=== Buscar producto ===\n");
  const char *buscar = "Monitor 27\"";
  int idx = buscar_producto(catalogo, n, buscar);
  if (idx >= 0) {
    printf("Encontrado '%s' en posicion %d\n", buscar, idx);
    imprimir_producto(&catalogo[idx]);
  } else {
    printf("'%s' no encontrado\n", buscar);
  }

  // Modificar un producto
  printf("\n=== Modificar stock ===\n");
  if (idx >= 0) {
    printf("Antes: stock = %d\n", catalogo[idx].stock);
    catalogo[idx].stock -= 3;  // Vender 3 unidades
    printf("Despues de vender 3: stock = %d\n", catalogo[idx].stock);
  }

  // Valor total del inventario
  printf("\n=== Valor total del inventario ===\n");
  printf("Total: $%.2f\n", valor_total_inventario(catalogo, n));

  // sizeof del array
  printf("\n=== Memoria ===\n");
  printf("sizeof(Producto)  = %zu bytes\n", sizeof(Producto));
  printf("sizeof(catalogo)  = %zu bytes (%d productos)\n",
         sizeof(catalogo), n);

  // Los structs son contiguos en el array
  printf("\nDirecciones (contiguas):\n");
  for (int i = 0; i < n; i++) {
    printf("  catalogo[%d] en %p\n", i, (void *)&catalogo[i]);
  }

  return 0;
}
