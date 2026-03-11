#include <stdio.h>
#include "particula.h"

Particula particula_crear(Vec3 pos, Color col, float radio) {
  return (Particula){.posicion = pos, .color = col, .radio = radio};
}

void particula_imprimir(const Particula *p) {
  printf("Particula: pos=(%.1f,%.1f,%.1f) color=(%.1f,%.1f,%.1f) r=%.1f\n",
         p->posicion.x, p->posicion.y, p->posicion.z,
         p->color.r, p->color.g, p->color.b, p->radio);
}
