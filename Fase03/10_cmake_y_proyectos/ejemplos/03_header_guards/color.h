#ifndef COLOR_H
#define COLOR_H

typedef struct {
  float r, g, b, a;
} Color;

Color color_crear(float r, float g, float b, float a);
void color_imprimir(Color c);

#endif // COLOR_H
