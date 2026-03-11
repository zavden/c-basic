#include <stdio.h>
#include <string.h>

typedef struct {
  float x, y;
} Vec2;

// --- Pasar por VALOR: la función recibe una COPIA ---
Vec2 sumar_valor(Vec2 a, Vec2 b) {
  // a y b son copias. Modificarlas no afecta a los originales.
  Vec2 resultado = {a.x + b.x, a.y + b.y};
  return resultado;
}

// --- Pasar por PUNTERO: la función accede al ORIGINAL ---
void sumar_puntero(const Vec2 *a, const Vec2 *b, Vec2 *resultado) {
  resultado->x = a->x + b->x;
  resultado->y = a->y + b->y;
}

// --- Modificar via puntero ---
void normalizar(Vec2 *v) {
  float mag = sqrtf(v->x * v->x + v->y * v->y);
  if (mag > 0.0001f) {
    v->x /= mag;
    v->y /= mag;
  }
}

// --- Retornar struct (constructor) ---
Vec2 vec2_crear(float x, float y) {
  return (Vec2){.x = x, .y = y};
}

// --- Struct grande: siempre por puntero ---
typedef struct {
  char datos[4096];
  int contadores[1000];
} DatosGrandes;

void procesar_grande(const DatosGrandes *d) {
  // Solo 8 bytes (puntero), no 8096 bytes (copia)
  printf("  Primer byte: %d\n", d->datos[0]);
}

int main() {
  printf("=== Struct en funciones: valor vs puntero ===\n\n");

  Vec2 a = {3.0f, 0.0f};
  Vec2 b = {0.0f, 4.0f};

  // Por valor: simple pero copia
  printf("--- Por valor ---\n");
  Vec2 r1 = sumar_valor(a, b);
  printf("  sumar_valor: (%.1f, %.1f)\n", r1.x, r1.y);

  // Por puntero: eficiente y puede modificar
  printf("\n--- Por puntero ---\n");
  Vec2 r2;
  sumar_puntero(&a, &b, &r2);
  printf("  sumar_puntero: (%.1f, %.1f)\n", r2.x, r2.y);

  // Modificar in-place
  printf("\n--- Modificar in-place ---\n");
  Vec2 v = {3.0f, 4.0f};
  printf("  Antes: (%.1f, %.1f)\n", v.x, v.y);
  normalizar(&v);
  printf("  Normalizado: (%.4f, %.4f)\n", v.x, v.y);

  // Constructor
  printf("\n--- Retornar struct (constructor) ---\n");
  Vec2 nuevo = vec2_crear(10.0f, 20.0f);
  printf("  vec2_crear: (%.1f, %.1f)\n", nuevo.x, nuevo.y);

  // Struct grande: siempre puntero
  printf("\n--- Struct grande ---\n");
  DatosGrandes d = {0};
  d.datos[0] = 42;
  printf("sizeof(DatosGrandes) = %zu bytes\n", sizeof(DatosGrandes));
  printf("Pasar por valor copiaria %zu bytes. Por puntero: 8.\n",
         sizeof(DatosGrandes));
  procesar_grande(&d);

  // Resumen
  printf("\n=== Cuando usar cada uno ===\n");
  printf("  Struct pequeno (<= 16 bytes): valor o puntero.\n");
  printf("  Struct grande: SIEMPRE puntero.\n");
  printf("  Necesitas modificar el original: puntero.\n");
  printf("  Solo lectura: const puntero.\n");

  return 0;
}
