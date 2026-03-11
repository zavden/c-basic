#include <stdio.h>
#include "vector.h"
#include "file_utils.h"

// Ejemplo 14: Makefile "production-ready" con todas las features.

int main() {
  printf("=== Makefile Completo ===\n\n");

  Vec3 a = vec3_crear(1, 2, 3);
  Vec3 b = vec3_crear(4, 5, 6);
  Vec3 c = vec3_sumar(a, b);

  printf("a = "); vec3_imprimir(a);
  printf("b = "); vec3_imprimir(b);
  printf("a + b = "); vec3_imprimir(c);
  printf("|a+b| = %.4f\n\n", vec3_longitud(c));

  // Probar file_utils
  const char *ruta = "assets/datos.txt";
  int lineas = contar_lineas(ruta);
  if (lineas >= 0) {
    printf("Archivo '%s': %d lineas\n", ruta, lineas);
  } else {
    printf("No se pudo leer '%s'\n", ruta);
  }

  return 0;
}
