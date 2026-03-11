#include <stdio.h>
#include "color.h"

Color color_crear(float r, float g, float b, float a) {
  return (Color){r, g, b, a};
}

void color_imprimir(Color c) {
  printf("Color(%.2f, %.2f, %.2f, %.2f)\n", c.r, c.g, c.b, c.a);
}
