#include <stdio.h>
#include <math.h>

typedef struct {
  float x, y;
} Vec2;

float distancia(Vec2 a, Vec2 b) {
  float dx = b.x - a.x;
  float dy = b.y - a.y;
  return sqrtf(dx * dx + dy * dy);
}

Vec2 sumar(Vec2 a, Vec2 b) {
  Vec2 resultado = {
    .x = a.x + b.x,
    .y = a.y + b.y,
  };
  return resultado;
}

Vec2 escalar(Vec2 v, float factor) {
  return (Vec2){.x = v.x * factor, .y = v.y * factor};
}

int main() {
  printf("=== Acceso a campos de struct ===\n\n");

  Vec2 posicion = {3.0f, 4.0f};
  Vec2 velocidad = {1.0f, -0.5f};

  // Leer campos con .
  printf("Posicion: (%.1f, %.1f)\n", posicion.x, posicion.y);
  printf("Velocidad: (%.1f, %.1f)\n\n", velocidad.x, velocidad.y);

  // Escribir campos con .
  posicion.x += velocidad.x;
  posicion.y += velocidad.y;
  printf("Despues de mover: (%.1f, %.1f)\n\n", posicion.x, posicion.y);

  // Funciones que reciben y retornan structs
  printf("=== Funciones con structs ===\n");
  Vec2 a = {0.0f, 0.0f};
  Vec2 b = {3.0f, 4.0f};
  printf("Distancia de (%.0f,%.0f) a (%.0f,%.0f) = %.2f\n",
         a.x, a.y, b.x, b.y, distancia(a, b));

  Vec2 suma = sumar(a, b);
  printf("Suma: (%.1f, %.1f)\n", suma.x, suma.y);

  Vec2 escalado = escalar(b, 2.0f);
  printf("(%.0f, %.0f) * 2 = (%.1f, %.1f)\n",
         b.x, b.y, escalado.x, escalado.y);

  // Compound literal: struct temporal sin nombre
  printf("\n=== Compound literal ===\n");
  float d = distancia((Vec2){0, 0}, (Vec2){1, 1});
  printf("Distancia (0,0) a (1,1) = %.4f\n", d);

  // Array de structs con acceso a campos
  printf("\n=== Array de structs ===\n");
  Vec2 vertices[] = {
    {0.0f, 0.0f},
    {1.0f, 0.0f},
    {0.5f, 1.0f},
  };
  int n = sizeof(vertices) / sizeof(vertices[0]);

  for (int i = 0; i < n; i++) {
    printf("  vertices[%d] = (%.1f, %.1f)\n", i,
           vertices[i].x, vertices[i].y);
  }

  return 0;
}
