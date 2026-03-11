#include <stdio.h>

// Sin typedef: debes escribir "struct" cada vez
struct PuntoSinTypedef {
  float x, y;
};

// Con typedef: creas un alias limpio
typedef struct {
  float x, y;
} Punto;

// Typedef con nombre (necesario para auto-referencia)
typedef struct Nodo {
  int dato;
  struct Nodo *siguiente;  // Se referencia a sí mismo
} Nodo;

// Typedef para enum
typedef enum {
  FORMA_CIRCULO,
  FORMA_RECTANGULO,
  FORMA_TRIANGULO,
} TipoForma;

// Struct con enum como campo
typedef struct {
  TipoForma tipo;
  float x, y;
  union {
    float radio;           // Para círculos
    struct { float w, h; }; // Para rectángulos (struct anónimo)
  };
} Forma;

void imprimir_forma(const Forma *f) {
  const char *nombres[] = {"Circulo", "Rectangulo", "Triangulo"};
  printf("  %s en (%.1f, %.1f)", nombres[f->tipo], f->x, f->y);
  if (f->tipo == FORMA_CIRCULO) {
    printf(" radio=%.1f", f->radio);
  } else if (f->tipo == FORMA_RECTANGULO) {
    printf(" %0.1fx%.1f", f->w, f->h);
  }
  printf("\n");
}

int main() {
  printf("=== typedef struct ===\n\n");

  // Sin typedef
  struct PuntoSinTypedef p1;
  p1.x = 1.0f;
  p1.y = 2.0f;
  printf("Sin typedef: struct PuntoSinTypedef p1 = (%.0f, %.0f)\n",
         p1.x, p1.y);

  // Con typedef
  Punto p2 = {3.0f, 4.0f};
  printf("Con typedef: Punto p2 = (%.0f, %.0f)\n\n", p2.x, p2.y);

  // Nodo auto-referenciado (base de listas enlazadas)
  printf("=== Struct auto-referenciado ===\n");
  Nodo n3 = {.dato = 30, .siguiente = NULL};
  Nodo n2 = {.dato = 20, .siguiente = &n3};
  Nodo n1 = {.dato = 10, .siguiente = &n2};

  printf("Lista: ");
  Nodo *actual = &n1;
  while (actual != NULL) {
    printf("%d", actual->dato);
    if (actual->siguiente != NULL) printf(" -> ");
    actual = actual->siguiente;
  }
  printf(" -> NULL\n\n");

  // Typedef con enum
  printf("=== Struct con enum (variant/tagged union) ===\n");
  Forma formas[] = {
    {.tipo = FORMA_CIRCULO, .x = 10, .y = 20, .radio = 5.0f},
    {.tipo = FORMA_RECTANGULO, .x = 30, .y = 40, .w = 8.0f, .h = 3.0f},
    {.tipo = FORMA_TRIANGULO, .x = 50, .y = 60},
  };

  for (int i = 0; i < 3; i++) {
    imprimir_forma(&formas[i]);
  }

  return 0;
}
