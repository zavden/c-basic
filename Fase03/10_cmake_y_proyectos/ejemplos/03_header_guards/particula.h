#ifndef PARTICULA_H
#define PARTICULA_H

// particula.h incluye vector.h y color.h
// Gracias a los header guards, si main.c también los incluye,
// no hay problema de doble definición.
#include "vector.h"
#include "color.h"

typedef struct {
  Vec3 posicion;
  Color color;
  float radio;
} Particula;

Particula particula_crear(Vec3 pos, Color col, float radio);
void particula_imprimir(const Particula *p);

#endif // PARTICULA_H
