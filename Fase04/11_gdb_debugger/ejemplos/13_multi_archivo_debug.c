#include <stdio.h>
#include <math.h>

// Depurar un programa con múltiples funciones (simula multi-archivo).
// Sesión sugerida:
//   (gdb) break main
//   (gdb) run
//   (gdb) step            ← entrar en vec_crear
//   (gdb) finish           ← salir de vec_crear
//   (gdb) step             ← entrar en vec_longitud
//   (gdb) print v.x
//   (gdb) print v.y
//   (gdb) print v.z
//   (gdb) bt               ← ver pila de llamadas

typedef struct {
  float x, y, z;
} Vec3;

Vec3 vec_crear(float x, float y, float z) {
  return (Vec3){x, y, z};
}

float vec_longitud(Vec3 v) {
  return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vec3 vec_normalizar(Vec3 v) {
  float len = vec_longitud(v);
  if (len == 0.0f) {
    return (Vec3){0, 0, 0};
  }
  return (Vec3){v.x / len, v.y / len, v.z / len};
}

float vec_dot(Vec3 a, Vec3 b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

void vec_imprimir(const char *nombre, Vec3 v) {
  printf("  %s = (%.4f, %.4f, %.4f)\n", nombre, v.x, v.y, v.z);
}

int main() {
  printf("=== Multi-archivo debug ===\n\n");

  Vec3 a = vec_crear(3.0f, 4.0f, 0.0f);
  Vec3 b = vec_crear(1.0f, 0.0f, 0.0f);

  vec_imprimir("a", a);
  vec_imprimir("b", b);

  printf("\n  |a| = %.4f\n", vec_longitud(a));
  printf("  |b| = %.4f\n", vec_longitud(b));

  Vec3 a_norm = vec_normalizar(a);
  vec_imprimir("a normalizado", a_norm);
  printf("  |a_norm| = %.4f (deberia ser 1.0)\n", vec_longitud(a_norm));

  float dot = vec_dot(a, b);
  printf("\n  a · b = %.4f\n", dot);

  // Caso especial: vector cero
  Vec3 cero = vec_crear(0, 0, 0);
  Vec3 cero_norm = vec_normalizar(cero);
  vec_imprimir("cero normalizado", cero_norm);

  return 0;
}
