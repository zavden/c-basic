#include "vector.h"
#include <math.h>

Vec3 vec3_crear(float x, float y, float z) {
  return (Vec3){x, y, z};
}

Vec3 vec3_sumar(Vec3 a, Vec3 b) {
  return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

float vec3_longitud(Vec3 v) {
  return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}
