// RETO 02: Reducir el tamaño total al mínimo
//
// Tu tarea:
// 1. Compilar este programa con la configuración por defecto:
//    emcc 02_reducir_tamaño.c -o build/02_default.html -lm
//    ls -lh build/02_default.wasm build/02_default.js
//    Anotar los tamaños.
//
// 2. Aplicar CADA optimización una por una y medir el efecto:
//    a) Solo -Os:
//       emcc 02_reducir_tamaño.c -o build/02_Os.html -Os -lm
//    b) -Os + --closure 1:
//       emcc 02_reducir_tamaño.c -o build/02_closure.html -Os --closure 1 -lm
//    c) + NO_FILESYSTEM:
//       emcc 02_reducir_tamaño.c -o build/02_nofs.html -Os --closure 1 -s NO_FILESYSTEM=1 -lm
//    d) + ASSERTIONS=0:
//       emcc 02_reducir_tamaño.c -o build/02_noassert.html -Os --closure 1 -s NO_FILESYSTEM=1 -s ASSERTIONS=0 -lm
//    e) + EXPORTED_FUNCTIONS mínimo:
//       emcc 02_reducir_tamaño.c -o build/02_min.html -Os --closure 1 -s NO_FILESYSTEM=1 -s ASSERTIONS=0 -s EXPORTED_FUNCTIONS="['_main']" -lm
//
// 3. Verificar que TODAS las versiones funcionan igual
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <math.h>

typedef struct {
  double x, y;
} Vec2;

double vec2_mag(Vec2 v) {
  return sqrt(v.x * v.x + v.y * v.y);
}

Vec2 vec2_normalizar(Vec2 v) {
  double m = vec2_mag(v);
  if (m < 1e-10) return (Vec2){0, 0};
  return (Vec2){v.x / m, v.y / m};
}

double vec2_dot(Vec2 a, Vec2 b) {
  return a.x * b.x + a.y * b.y;
}

double vec2_angulo_entre(Vec2 a, Vec2 b) {
  double d = vec2_dot(vec2_normalizar(a), vec2_normalizar(b));
  if (d > 1.0) d = 1.0;
  if (d < -1.0) d = -1.0;
  return acos(d) * 180.0 / acos(-1.0);
}

int main() {
  printf("=== Reducir tamaño al minimo ===\n\n");

  Vec2 vectores[] = {
    {3, 4}, {1, 0}, {0, 1}, {-1, 1}, {5, 12},
  };
  int n = 5;

  printf("--- Vectores ---\n");
  for (int i = 0; i < n; i++) {
    Vec2 norm = vec2_normalizar(vectores[i]);
    printf("  v%d = (%.1f, %.1f)  |v| = %.4f  norm = (%.4f, %.4f)\n",
           i, vectores[i].x, vectores[i].y,
           vec2_mag(vectores[i]), norm.x, norm.y);
  }

  printf("\n--- Angulos entre vectores ---\n");
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      double angulo = vec2_angulo_entre(vectores[i], vectores[j]);
      printf("  v%d ∠ v%d = %.2f°\n", i, j, angulo);
    }
  }

  return 0;
}

// TODO: Completa esta tabla con tus resultados:
//
// | Configuración           | .wasm (KB) | .js (KB) | Total (KB) |
// |------------------------|-----------|---------|-----------|
// | Default                |           |         |           |
// | -Os                    |           |         |           |
// | -Os --closure 1        |           |         |           |
// | + NO_FILESYSTEM        |           |         |           |
// | + ASSERTIONS=0         |           |         |           |
// | + EXPORTED_FUNCTIONS   |           |         |           |
//
// 1. ¿Cuál fue la reducción total (%)? ___
// 2. ¿Qué optimización tuvo más impacto? ___
// 3. ¿El programa funciona igual en todas las versiones? ___
