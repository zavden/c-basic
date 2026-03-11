#include <stdio.h>

int main() {
  // sizeof() le pregunta al compilador cuántos BYTES ocupa cada tipo.
  // Esto se resuelve en TIEMPO DE COMPILACIÓN, no cuesta nada en ejecución.
  // %zu es el especificador correcto para sizeof (tipo size_t).

  printf("=== Tamaño de cada tipo en BYTES ===\n\n");

  printf("char      : %zu byte\n", sizeof(char));
  printf("int       : %zu bytes\n", sizeof(int));
  printf("long      : %zu bytes\n", sizeof(long));
  printf("float     : %zu bytes\n", sizeof(float));
  printf("double    : %zu bytes\n", sizeof(double));

  printf("\n=== Tamaño de variables concretas ===\n\n");

  int x = 42;
  double y = 3.14;

  // sizeof también funciona con variables, no solo con tipos
  printf("sizeof(x) donde x es int    : %zu bytes\n", sizeof(x));
  printf("sizeof(y) donde y es double : %zu bytes\n", sizeof(y));

  // Dato mental: 1 byte = 8 bits.
  // Un int de 4 bytes = 32 bits = puede representar 2^32 valores distintos.
  printf("\nUn int de %zu bytes = %zu bits\n", sizeof(int), sizeof(int) * 8);

  return 0;
}
