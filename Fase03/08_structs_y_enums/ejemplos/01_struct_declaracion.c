#include <stdio.h>
#include <stddef.h>

// Un struct agrupa variables de distintos tipos bajo un solo nombre.
// En Python sería similar a una @dataclass o un dict con claves fijas.

struct Punto {
  float x;
  float y;
};

int main() {
  printf("=== Declaracion de struct ===\n\n");

  // Declarar sin inicializar (campos con basura)
  struct Punto p1;
  printf("p1 sin inicializar: x=%f, y=%f (basura)\n", p1.x, p1.y);

  // Asignar valores con el operador .
  p1.x = 10.0f;
  p1.y = 20.0f;
  printf("p1 despues de asignar: x=%.1f, y=%.1f\n\n", p1.x, p1.y);

  // sizeof: tamaño total del struct
  printf("=== Tamano en memoria ===\n");
  printf("sizeof(float)        = %zu\n", sizeof(float));
  printf("sizeof(struct Punto) = %zu (2 floats contiguos)\n\n",
         sizeof(struct Punto));

  // Dirección del struct y de sus campos
  printf("=== Direcciones ===\n");
  printf("&p1   = %p (inicio del struct)\n", (void *)&p1);
  printf("&p1.x = %p (primer campo)\n", (void *)&p1.x);
  printf("&p1.y = %p (segundo campo)\n", (void *)&p1.y);
  printf("Nota: &p1 == &p1.x (el struct empieza en su primer campo)\n\n");

  // offsetof: distancia de cada campo al inicio del struct
  printf("=== offsetof ===\n");
  printf("offsetof(Punto, x) = %zu bytes\n", offsetof(struct Punto, x));
  printf("offsetof(Punto, y) = %zu bytes\n", offsetof(struct Punto, y));

  // Struct con padding
  printf("\n=== Padding ===\n");
  struct ConPadding {
    char  a;    // 1 byte
    int   b;    // 4 bytes (alineado a 4 → 3 bytes de padding después de a)
    char  c;    // 1 byte + 3 bytes de padding final
  };

  printf("sizeof(char) + sizeof(int) + sizeof(char) = %zu (suma)\n",
         sizeof(char) + sizeof(int) + sizeof(char));
  printf("sizeof(struct ConPadding) = %zu (con padding)\n",
         sizeof(struct ConPadding));
  printf("offsetof(a) = %zu\n", offsetof(struct ConPadding, a));
  printf("offsetof(b) = %zu (3 bytes de padding despues de a)\n",
         offsetof(struct ConPadding, b));
  printf("offsetof(c) = %zu\n", offsetof(struct ConPadding, c));

  return 0;
}
