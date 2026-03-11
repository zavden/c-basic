#include <stdio.h>

// Structs dentro de structs: modelar datos jerárquicos

typedef struct {
  float x, y;
} Vec2;

typedef struct {
  float r, g, b, a;
} Color;

typedef struct {
  Vec2 posicion;
  Vec2 velocidad;
  Color color;
  float radio;
  int activa;
} Particula;

typedef struct {
  char nombre[20];
  Vec2 min;  // Esquina inferior izquierda
  Vec2 max;  // Esquina superior derecha
} Region;

typedef struct {
  Region limites;
  Particula particulas[100];
  int num_particulas;
  float gravedad;
} Mundo;

void imprimir_particula(const Particula *p, int idx) {
  printf("  [%d] pos=(%.1f,%.1f) vel=(%.1f,%.1f) color=(%.1f,%.1f,%.1f) "
         "r=%.1f %s\n",
         idx, p->posicion.x, p->posicion.y,
         p->velocidad.x, p->velocidad.y,
         p->color.r, p->color.g, p->color.b,
         p->radio, p->activa ? "ACTIVA" : "inactiva");
}

void actualizar_particula(Particula *p, float dt, float gravedad) {
  if (!p->activa) return;
  p->velocidad.y += gravedad * dt;
  p->posicion.x += p->velocidad.x * dt;
  p->posicion.y += p->velocidad.y * dt;
}

int main() {
  printf("=== Structs anidadas ===\n\n");

  // Inicialización anidada con designated initializers
  Particula p1 = {
    .posicion = {.x = 10.0f, .y = 50.0f},
    .velocidad = {.x = 2.0f, .y = 0.0f},
    .color = {.r = 1.0f, .g = 0.0f, .b = 0.0f, .a = 1.0f},
    .radio = 3.0f,
    .activa = 1,
  };

  printf("Particula inicial:\n");
  imprimir_particula(&p1, 0);

  // Acceso a campos anidados con .
  printf("\nAcceso a campos anidados:\n");
  printf("  p1.posicion.x = %.1f\n", p1.posicion.x);
  printf("  p1.color.r = %.1f\n", p1.color.r);

  // Simular 5 pasos
  float dt = 0.1f;
  float gravedad = -9.8f;

  printf("\nSimulacion (5 pasos, dt=%.1f, g=%.1f):\n", dt, gravedad);
  for (int i = 0; i < 5; i++) {
    actualizar_particula(&p1, dt, gravedad);
    printf("  t=%.1f: pos=(%.2f, %.2f)\n",
           (i + 1) * dt, p1.posicion.x, p1.posicion.y);
  }

  // Mundo: struct que contiene array de structs
  printf("\n=== Mundo con particulas ===\n");
  Mundo mundo = {
    .limites = {
      .nombre = "Sala principal",
      .min = {0.0f, 0.0f},
      .max = {100.0f, 100.0f},
    },
    .gravedad = -9.8f,
    .num_particulas = 3,
    .particulas = {
      {.posicion = {10, 80}, .velocidad = {1, 0},
       .color = {1, 0, 0, 1}, .radio = 2, .activa = 1},
      {.posicion = {50, 90}, .velocidad = {0, -1},
       .color = {0, 1, 0, 1}, .radio = 3, .activa = 1},
      {.posicion = {80, 70}, .velocidad = {-1, 0.5},
       .color = {0, 0, 1, 1}, .radio = 1, .activa = 1},
    },
  };

  printf("Mundo: \"%s\" (%.0f x %.0f)\n",
         mundo.limites.nombre,
         mundo.limites.max.x, mundo.limites.max.y);
  printf("Particulas (%d):\n", mundo.num_particulas);
  for (int i = 0; i < mundo.num_particulas; i++) {
    imprimir_particula(&mundo.particulas[i], i);
  }

  // sizeof
  printf("\nsizeof:\n");
  printf("  Vec2      = %zu\n", sizeof(Vec2));
  printf("  Color     = %zu\n", sizeof(Color));
  printf("  Particula = %zu\n", sizeof(Particula));
  printf("  Mundo     = %zu\n", sizeof(Mundo));

  return 0;
}
