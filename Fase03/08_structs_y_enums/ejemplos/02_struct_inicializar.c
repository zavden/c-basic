#include <stdio.h>
#include <string.h>

typedef struct {
  char nombre[50];
  int edad;
  float altura;
} Persona;

void imprimir_persona(const Persona *p) {
  printf("  Nombre: %s, Edad: %d, Altura: %.2f m\n",
         p->nombre, p->edad, p->altura);
}

int main() {
  printf("=== Formas de inicializar structs ===\n\n");

  // 1. Inicialización posicional (orden de declaración)
  printf("--- 1. Posicional ---\n");
  Persona p1 = {"Ana Garcia", 25, 1.68f};
  imprimir_persona(&p1);

  // 2. Designated initializers (C99) — la mejor opción
  printf("\n--- 2. Designated initializers ---\n");
  Persona p2 = {
    .nombre = "Carlos Lopez",
    .edad = 30,
    .altura = 1.75f,
  };
  imprimir_persona(&p2);

  // 3. Orden libre con designated initializers
  printf("\n--- 3. Orden libre ---\n");
  Persona p3 = {
    .altura = 1.80f,
    .nombre = "Pedro Ruiz",
    .edad = 22,
  };
  imprimir_persona(&p3);

  // 4. Campos omitidos = cero
  printf("\n--- 4. Campos omitidos (= 0) ---\n");
  Persona p4 = {.nombre = "Maria"};
  // edad = 0, altura = 0.0
  imprimir_persona(&p4);

  // 5. Todo a cero
  printf("\n--- 5. Todo a cero ---\n");
  Persona p5 = {0};
  printf("  Nombre: \"%s\", Edad: %d, Altura: %.2f\n",
         p5.nombre, p5.edad, p5.altura);

  // 6. Asignación campo por campo
  printf("\n--- 6. Campo por campo ---\n");
  Persona p6;
  strncpy(p6.nombre, "Laura Diaz", sizeof(p6.nombre) - 1);
  p6.nombre[sizeof(p6.nombre) - 1] = '\0';
  p6.edad = 28;
  p6.altura = 1.62f;
  imprimir_persona(&p6);

  // 7. Copia de structs (asignación directa)
  printf("\n--- 7. Copia con = ---\n");
  Persona p7 = p2;  // Copia TODOS los campos
  printf("  p7 (copia de p2):\n");
  imprimir_persona(&p7);

  // Modificar la copia no afecta al original
  p7.edad = 99;
  printf("  Despues de p7.edad = 99:\n");
  printf("  p7.edad = %d, p2.edad = %d (independientes)\n",
         p7.edad, p2.edad);

  return 0;
}
