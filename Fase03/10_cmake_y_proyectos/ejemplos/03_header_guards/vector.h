#ifndef VECTOR_H
#define VECTOR_H

// Sin este guard, si dos headers incluyen vector.h,
// el compilador vería la definición de Vec3 dos veces → error.

typedef struct {
  float x, y, z;
} Vec3;

Vec3 vec3_crear(float x, float y, float z);
Vec3 vec3_sumar(Vec3 a, Vec3 b);
float vec3_longitud(Vec3 v);

#endif // VECTOR_H
