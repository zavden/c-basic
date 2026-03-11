#include <stdio.h>
#include "vector.h"
#include "utils.h"

int main() {
  printf("=== CMake con multiples archivos ===\n\n");

  Vec3 a = vec3_crear(1, 2, 3);
  Vec3 b = vec3_crear(4, 5, 6);
  Vec3 c = vec3_sumar(a, b);

  printf("a = "); vec3_imprimir(a);
  printf("b = "); vec3_imprimir(b);
  printf("a + b = "); vec3_imprimir(c);
  printf("Longitud de (a+b) = %.4f\n\n", vec3_longitud(c));

  saludar("CMake multi-archivo");

  return 0;
}
