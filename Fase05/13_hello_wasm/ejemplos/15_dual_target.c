#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Dual-target: el MISMO código compila con gcc Y con emcc.
//
// Compilar nativo:
//   gcc -Wall -Wextra -std=c11 15_dual_target.c -o 15_nativo -lm
//   ./15_nativo
//
// Compilar para web:
//   emcc -O2 15_dual_target.c -o 15_web.html -lm
//   python3 -m http.server 8080
//   → http://localhost:8080/15_web.html
//
// Puedes usar #ifdef __EMSCRIPTEN__ para código específico de Wasm.

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

// Detección de plataforma
void imprimir_plataforma() {
  printf("--- Plataforma ---\n");
#ifdef __EMSCRIPTEN__
  printf("  Compilado con: Emscripten (emcc)\n");
  printf("  Target: WebAssembly\n");
  printf("  Entorno: Navegador web\n");
#else
  printf("  Compilado con: GCC/Clang nativo\n");
  printf("  Target: Ejecutable nativo\n");
  printf("  Entorno: Terminal\n");
#endif
  printf("  sizeof(void*) = %zu bytes\n", sizeof(void *));
  printf("  sizeof(long)  = %zu bytes\n", sizeof(long));
}

// Función de cálculo: idéntica en ambas plataformas
typedef struct {
  double x, y;
} Punto;

double distancia(Punto a, Punto b) {
  double dx = b.x - a.x;
  double dy = b.y - a.y;
  return sqrt(dx * dx + dy * dy);
}

double perimetro_poligono(Punto *puntos, int n) {
  double total = 0.0;
  for (int i = 0; i < n; i++) {
    total += distancia(puntos[i], puntos[(i + 1) % n]);
  }
  return total;
}

double area_poligono(Punto *puntos, int n) {
  // Fórmula del shoelace
  double area = 0.0;
  for (int i = 0; i < n; i++) {
    int j = (i + 1) % n;
    area += puntos[i].x * puntos[j].y;
    area -= puntos[j].x * puntos[i].y;
  }
  return fabs(area) / 2.0;
}

int main() {
  printf("=== Dual target: gcc + emcc ===\n\n");

  imprimir_plataforma();

  // Crear un polígono (pentágono regular)
  printf("\n--- Pentagono regular ---\n");
  int n = 5;
  double radio = 10.0;
  double pi = acos(-1.0);

  Punto *vertices = malloc((size_t)n * sizeof(Punto));
  if (vertices == NULL) {
    fprintf(stderr, "Error de memoria\n");
    return 1;
  }

  for (int i = 0; i < n; i++) {
    double angulo = 2.0 * pi * i / n - pi / 2.0;
    vertices[i].x = radio * cos(angulo);
    vertices[i].y = radio * sin(angulo);
    printf("  V%d = (%.4f, %.4f)\n", i, vertices[i].x, vertices[i].y);
  }

  double perim = perimetro_poligono(vertices, n);
  double area = area_poligono(vertices, n);

  printf("\n  Perimetro = %.4f\n", perim);
  printf("  Area      = %.4f\n", area);
  printf("  Radio     = %.4f\n", radio);

  // Comparar con fórmulas exactas
  double perim_exacto = 2.0 * n * radio * sin(pi / n);
  double area_exacta = 0.5 * n * radio * radio * sin(2.0 * pi / n);
  printf("\n  Perimetro exacto = %.4f (diff = %.2e)\n",
         perim_exacto, fabs(perim - perim_exacto));
  printf("  Area exacta      = %.4f (diff = %.2e)\n",
         area_exacta, fabs(area - area_exacta));

  free(vertices);

  printf("\nEl mismo codigo, el mismo resultado.\n");
  printf("Solo cambia el compilador: gcc o emcc.\n");

  return 0;
}
