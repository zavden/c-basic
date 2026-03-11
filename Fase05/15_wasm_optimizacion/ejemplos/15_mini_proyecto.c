#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

// Mini-proyecto de fase: Geometría 2D compilada a Wasm.
//
// Este ejemplo combina todo lo aprendido en la Fase 5:
//   - Módulo 13: compilar con emcc, servir localmente
//   - Módulo 14: exportar funciones, interop JS↔C
//   - Módulo 15: optimizar, inspeccionar
//
// Compilar nativo (para test):
//   gcc -Wall -std=c11 15_mini_proyecto.c -o 15_nativo -lm
//
// Compilar Wasm optimizado:
//   emcc 15_mini_proyecto.c -o build/15.html \
//     -Os --closure 1 -lm \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1
//
// Verificar tamaño:
//   ls -lh build/15.wasm build/15.js
//
// Inspeccionar:
//   wasm-objdump -x build/15.wasm | grep Export

// === TIPOS ===

typedef struct {
  double x, y;
} Punto;

typedef struct {
  Punto *vertices;
  int n;
  char nombre[30];
} Poligono;

// === FUNCIONES DE PUNTO ===

#ifdef __EMSCRIPTEN__
EMSCRIPTEN_KEEPALIVE
#endif
double punto_distancia(double x1, double y1, double x2, double y2) {
  double dx = x2 - x1, dy = y2 - y1;
  return sqrt(dx * dx + dy * dy);
}

#ifdef __EMSCRIPTEN__
EMSCRIPTEN_KEEPALIVE
#endif
double punto_angulo(double x1, double y1, double x2, double y2) {
  return atan2(y2 - y1, x2 - x1) * 180.0 / acos(-1.0);
}

// === FUNCIONES DE POLÍGONO ===

Poligono* poligono_crear(const char *nombre, int n) {
  Poligono *p = malloc(sizeof(Poligono));
  if (p == NULL) return NULL;
  p->vertices = malloc((size_t)n * sizeof(Punto));
  if (p->vertices == NULL) { free(p); return NULL; }
  p->n = n;
  strncpy(p->nombre, nombre, sizeof(p->nombre) - 1);
  p->nombre[sizeof(p->nombre) - 1] = '\0';
  return p;
}

void poligono_destruir(Poligono *p) {
  if (p != NULL) {
    free(p->vertices);
    free(p);
  }
}

Poligono* poligono_regular(const char *nombre, int lados, double radio) {
  Poligono *p = poligono_crear(nombre, lados);
  if (p == NULL) return NULL;
  double pi = acos(-1.0);
  for (int i = 0; i < lados; i++) {
    double angulo = 2.0 * pi * i / lados - pi / 2.0;
    p->vertices[i].x = radio * cos(angulo);
    p->vertices[i].y = radio * sin(angulo);
  }
  return p;
}

double poligono_perimetro(const Poligono *p) {
  double total = 0;
  for (int i = 0; i < p->n; i++) {
    int j = (i + 1) % p->n;
    total += punto_distancia(
      p->vertices[i].x, p->vertices[i].y,
      p->vertices[j].x, p->vertices[j].y);
  }
  return total;
}

double poligono_area(const Poligono *p) {
  double area = 0;
  for (int i = 0; i < p->n; i++) {
    int j = (i + 1) % p->n;
    area += p->vertices[i].x * p->vertices[j].y;
    area -= p->vertices[j].x * p->vertices[i].y;
  }
  return fabs(area) / 2.0;
}

Punto poligono_centroide(const Poligono *p) {
  double cx = 0, cy = 0;
  for (int i = 0; i < p->n; i++) {
    cx += p->vertices[i].x;
    cy += p->vertices[i].y;
  }
  return (Punto){cx / p->n, cy / p->n};
}

void poligono_imprimir(const Poligono *p) {
  printf("  %s (%d lados):\n", p->nombre, p->n);
  for (int i = 0; i < p->n; i++) {
    printf("    V%d = (%.4f, %.4f)\n", i, p->vertices[i].x, p->vertices[i].y);
  }
  Punto c = poligono_centroide(p);
  printf("    Centroide: (%.4f, %.4f)\n", c.x, c.y);
  printf("    Perimetro: %.4f\n", poligono_perimetro(p));
  printf("    Area:      %.4f\n", poligono_area(p));
}

int main() {
  printf("=== Mini-proyecto: Geometria 2D en Wasm ===\n\n");

  // Crear polígonos regulares
  const char *nombres[] = {"Triangulo", "Cuadrado", "Pentagono", "Hexagono", "Octogono"};
  int lados[] = {3, 4, 5, 6, 8};
  double radio = 10.0;
  int n_poligonos = 5;

  for (int i = 0; i < n_poligonos; i++) {
    Poligono *p = poligono_regular(nombres[i], lados[i], radio);
    if (p != NULL) {
      poligono_imprimir(p);

      // Comparar con fórmulas exactas
      double pi = acos(-1.0);
      double area_exacta = 0.5 * lados[i] * radio * radio * sin(2.0 * pi / lados[i]);
      printf("    Area exacta: %.4f (error: %.2e)\n\n",
             area_exacta, fabs(poligono_area(p) - area_exacta));

      poligono_destruir(p);
    }
  }

  // Convergencia: polígono regular → círculo
  printf("--- Convergencia a circulo (radio=%.1f) ---\n", radio);
  printf("  %6s  %12s  %12s\n", "Lados", "Area", "Area/pi*r²");
  double pi = acos(-1.0);
  double area_circulo = pi * radio * radio;

  for (int n = 3; n <= 100; n++) {
    Poligono *p = poligono_regular("test", n, radio);
    if (p != NULL) {
      double area = poligono_area(p);
      if (n <= 10 || n % 10 == 0) {
        printf("  %6d  %12.4f  %12.8f\n", n, area, area / area_circulo);
      }
      poligono_destruir(p);
    }
  }
  printf("  circulo  %12.4f  %12.8f\n", area_circulo, 1.0);

  printf("\n0 memory leaks. Todo liberado con poligono_destruir.\n");
  return 0;
}
