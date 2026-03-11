#include <stdio.h>
#include "math_ops.h"
#include "string_ops.h"

int main() {
  printf("=== Makefile con reglas de patron ===\n\n");

  printf("sumar(3, 4) = %d\n", sumar(3, 4));
  printf("multiplicar(5, 6) = %d\n", multiplicar(5, 6));
  printf("potencia(2, 10) = %d\n", potencia(2, 10));

  printf("\n");
  imprimir_mayusculas("hola mundo");
  printf("longitud(\"test\") = %d\n", longitud("test"));

  return 0;
}
