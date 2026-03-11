#include <stdio.h>
#include "vector.h"
#include "color.h"
#include "particula.h"  // Incluye vector.h Y color.h internamente

int main() {
  printf("=== Header Guards ===\n\n");

  Vec3 pos = vec3_crear(1.0f, 2.0f, 3.0f);
  printf("Posicion: (%.1f, %.1f, %.1f)\n", pos.x, pos.y, pos.z);
  printf("Longitud: %.4f\n\n", vec3_longitud(pos));

  Color rojo = color_crear(1.0f, 0.0f, 0.0f, 1.0f);
  color_imprimir(rojo);

  printf("\n");
  Particula p = particula_crear(pos, rojo, 5.0f);
  particula_imprimir(&p);

  return 0;
}
