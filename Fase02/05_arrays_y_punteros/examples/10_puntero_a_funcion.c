#include <stdio.h>

// Las funciones también tienen dirección en memoria.
// Puedes guardar esa dirección en un "puntero a función".

int sumar(int a, int b) {
  return a + b;
}

int restar(int a, int b) {
  return a - b;
}

int multiplicar(int a, int b) {
  return a * b;
}

int main() {
  // Declarar un puntero a función:
  // tipo_retorno (*nombre)(tipos_de_parametros)
  int (*operacion)(int, int);

  printf("=== Puntero a funcion basico ===\n");

  // Asignar la función (el nombre de la función decae a puntero, como arrays)
  operacion = sumar;
  printf("operacion = sumar:       %d\n", operacion(10, 3));  // 13

  operacion = restar;
  printf("operacion = restar:      %d\n", operacion(10, 3));  // 7

  operacion = multiplicar;
  printf("operacion = multiplicar: %d\n", operacion(10, 3));  // 30

  // Dirección de las funciones
  printf("\n=== Direcciones de funciones ===\n");
  printf("&sumar       = %p\n", (void *)(long)sumar);
  printf("&restar      = %p\n", (void *)(long)restar);
  printf("&multiplicar = %p\n", (void *)(long)multiplicar);

  // Array de punteros a funciones (dispatch table)
  printf("\n=== Array de punteros a funciones ===\n");
  int (*ops[3])(int, int) = {sumar, restar, multiplicar};
  const char *nombres[] = {"sumar", "restar", "multiplicar"};

  for (int i = 0; i < 3; i++) {
    printf("  ops[%d](%s): 20 op 5 = %d\n", i, nombres[i], ops[i](20, 5));
  }

  // Caso de uso: menú con dispatch table
  printf("\n=== Menu con dispatch table ===\n");
  int opcion = 1;  // Simulamos que el usuario eligió "restar"
  int a = 100, b = 37;
  if (opcion >= 0 && opcion < 3) {
    printf("  Operacion '%s' de %d y %d = %d\n", nombres[opcion], a, b,
           ops[opcion](a, b));
  }

  return 0;
}
