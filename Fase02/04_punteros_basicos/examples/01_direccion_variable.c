#include <stdio.h>

int main() {
  // Cada variable vive en una dirección de memoria.
  // El operador & ("dirección de") te dice DÓNDE está.
  // %p es el especificador de formato para imprimir direcciones.

  int edad = 25;
  float altura = 1.75f;
  char inicial = 'D';

  printf("=== Valores ===\n");
  printf("edad    = %d\n", edad);
  printf("altura  = %.2f\n", altura);
  printf("inicial = '%c'\n", inicial);

  printf("\n=== Direcciones (con &) ===\n");
  printf("&edad    = %p\n", (void *)&edad);
  printf("&altura  = %p\n", (void *)&altura);
  printf("&inicial = %p\n", (void *)&inicial);

  // Nota: las direcciones cambian cada vez que ejecutas el programa.
  // Linux usa ASLR (Address Space Layout Randomization) por seguridad.

  printf("\n=== Tamaños ===\n");
  printf("sizeof(edad)    = %zu bytes\n", sizeof(edad));
  printf("sizeof(altura)  = %zu bytes\n", sizeof(altura));
  printf("sizeof(inicial) = %zu bytes\n", sizeof(inicial));

  // Observa que las direcciones suelen estar separadas por el tamaño
  // del tipo (4 bytes para int, 4 para float, 1 para char), aunque
  // el compilador puede reordenarlas o dejar huecos (padding).

  return 0;
}
