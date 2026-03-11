#include <stdio.h>
#include <math.h>

// Source maps: debuggear C en Chrome DevTools.
//
// Sin source maps (solo Wasm):
//   emcc 08_source_maps.c -o build/08_sin.html -O0 -lm
//
// Con source maps (-g4):
//   emcc 08_source_maps.c -o build/08_debug.html -O0 -g4 -lm
//
// Con -g4, Chrome DevTools muestra el código C original:
//   1. Abrir la página en Chrome
//   2. F12 → Sources
//   3. Buscar el archivo .c en el árbol
//   4. Poner breakpoints en líneas de C
//   5. Las variables aparecen en el panel de debug
//
// NOTA: -g4 aumenta mucho el tamaño. Solo usar en desarrollo.

typedef struct {
  double x, y;
} Punto;

double distancia(Punto a, Punto b) {
  double dx = b.x - a.x;
  double dy = b.y - a.y;
  return sqrt(dx * dx + dy * dy);
}

Punto punto_medio(Punto a, Punto b) {
  return (Punto){(a.x + b.x) / 2.0, (a.y + b.y) / 2.0};
}

double area_triangulo(Punto a, Punto b, Punto c) {
  // Fórmula del shoelace
  return fabs(
    a.x * (b.y - c.y) +
    b.x * (c.y - a.y) +
    c.x * (a.y - b.y)
  ) / 2.0;
}

int main() {
  printf("=== Source maps para debug ===\n\n");

  Punto vertices[] = {
    {0.0, 0.0},
    {4.0, 0.0},
    {2.0, 3.0},
  };

  printf("Triangulo:\n");
  for (int i = 0; i < 3; i++) {
    printf("  V%d = (%.1f, %.1f)\n", i, vertices[i].x, vertices[i].y);
  }

  // Poner breakpoint aquí para inspeccionar en DevTools
  printf("\nLados:\n");
  for (int i = 0; i < 3; i++) {
    int j = (i + 1) % 3;
    double d = distancia(vertices[i], vertices[j]);
    Punto m = punto_medio(vertices[i], vertices[j]);
    printf("  V%d-V%d: dist=%.4f, medio=(%.2f, %.2f)\n",
           i, j, d, m.x, m.y);
  }

  double area = area_triangulo(vertices[0], vertices[1], vertices[2]);
  printf("\nArea: %.4f\n", area);

  printf("\nCompila con -g4 para ver este codigo en Chrome DevTools.\n");
  printf("Pon breakpoints en las lineas y observa las variables.\n");

  return 0;
}
