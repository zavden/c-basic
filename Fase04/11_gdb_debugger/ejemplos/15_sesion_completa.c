#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Programa con MÚLTIPLES BUGS para una sesión completa de depuración.
// Contiene 4 bugs. Usa GDB para encontrarlos todos.
//
// Sesión sugerida:
//   (gdb) break main
//   (gdb) run
//   (gdb) next / step / print / bt según sea necesario
//
// Bug 1: en calcular_estadisticas (resultado incorrecto)
// Bug 2: en buscar_por_nombre (puede crashear)
// Bug 3: en copiar_inventario (memory leak)
// Bug 4: en aplicar_descuento (off-by-one)

typedef struct {
  char nombre[30];
  float precio;
  int stock;
} Producto;

typedef struct {
  float promedio;
  float maximo;
  float minimo;
  int total_stock;
} Estadisticas;

Estadisticas calcular_estadisticas(Producto *prods, int n) {
  Estadisticas est;
  est.maximo = prods[0].precio;
  est.minimo = prods[0].precio;
  est.total_stock = 0;

  float suma = 0;
  for (int i = 0; i < n; i++) {
    suma += prods[i].precio;
    est.total_stock += prods[i].stock;
    if (prods[i].precio > est.maximo) est.maximo = prods[i].precio;
    if (prods[i].precio > est.minimo) est.minimo = prods[i].precio;
    // BUG 1: ^^^ debería ser < para el mínimo
  }
  est.promedio = suma / n;
  return est;
}

int buscar_por_nombre(Producto *prods, int n, const char *nombre) {
  for (int i = 0; i < n; i++) {
    if (strcmp(prods[i].nombre, nombre) == 0) {
      return i;
    }
  }
  return -1;
}

Producto *copiar_inventario(Producto *orig, int n) {
  Producto *copia = malloc((size_t)n * sizeof(Producto));
  if (copia == NULL) return NULL;
  memcpy(copia, orig, (size_t)n * sizeof(Producto));
  return copia;  // BUG 3: el llamante nunca hace free (leak)
}

void aplicar_descuento(Producto *prods, int n, float porcentaje) {
  for (int i = 1; i <= n; i++) {  // BUG 4: empieza en 1 y usa <= n
    prods[i].precio *= (1.0f - porcentaje / 100.0f);
    // Cuando i==0 se salta, y cuando i==n accede fuera de limites
  }
}

void imprimir_producto(const Producto *p) {
  printf("  %-20s $%7.2f  stock=%d\n", p->nombre, p->precio, p->stock);
}

int main() {
  printf("=== Sesion completa de depuracion ===\n\n");

  Producto inventario[] = {
    {"Teclado mecanico", 89.99f, 15},
    {"Mouse gaming", 49.99f, 30},
    {"Monitor 27\"", 349.99f, 8},
    {"Auriculares", 29.99f, 50},
    {"Webcam HD", 59.99f, 20},
  };
  int n = sizeof(inventario) / sizeof(inventario[0]);

  // Mostrar inventario
  printf("--- Inventario ---\n");
  for (int i = 0; i < n; i++) {
    imprimir_producto(&inventario[i]);
  }

  // Bug 1: estadísticas incorrectas (mínimo == máximo)
  printf("\n--- Estadisticas ---\n");
  Estadisticas est = calcular_estadisticas(inventario, n);
  printf("  Promedio: $%.2f\n", est.promedio);
  printf("  Maximo:   $%.2f\n", est.maximo);
  printf("  Minimo:   $%.2f (deberia ser 29.99)\n", est.minimo);
  printf("  Stock:    %d unidades\n", est.total_stock);

  // Bug 2: buscar producto (funciona, pero ojo si se pasa NULL)
  printf("\n--- Buscar ---\n");
  int idx = buscar_por_nombre(inventario, n, "Monitor 27\"");
  if (idx >= 0) {
    printf("  Encontrado: ");
    imprimir_producto(&inventario[idx]);
  }

  idx = buscar_por_nombre(inventario, n, "Tablet");
  printf("  Tablet: %s\n", idx >= 0 ? "encontrado" : "no encontrado");

  // Bug 3: copiar inventario (leak)
  printf("\n--- Copiar inventario ---\n");
  Producto *copia = copiar_inventario(inventario, n);
  if (copia != NULL) {
    printf("  Copia creada (%d productos)\n", n);
    // BUG 3: nunca se llama free(copia)
  }

  // Bug 4: aplicar descuento (off-by-one)
  printf("\n--- Aplicar descuento 10%% ---\n");
  aplicar_descuento(inventario, n, 10.0f);
  for (int i = 0; i < n; i++) {
    imprimir_producto(&inventario[i]);
  }

  // Limpieza (falta free de copia)
  // free(copia);  ← BUG 3: esta línea debería estar activa

  printf("\n=== Fin ===\n");
  printf("Usa GDB para encontrar los 4 bugs!\n");

  return 0;
}

// CORRECCIONES:
// Bug 1: línea del mínimo: if (prods[i].precio < est.minimo)
// Bug 3: agregar free(copia) antes de terminar
// Bug 4: for (int i = 0; i < n; i++)  en vez de  for (int i = 1; i <= n; i++)
