#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
  float x, y, z;
} Vec3;

Vec3 vec3_crear(float x, float y, float z);
Vec3 vec3_sumar(Vec3 a, Vec3 b);
float vec3_longitud(Vec3 v);
void vec3_imprimir(Vec3 v);

#endif
