#include <stdio.h>
#include <stdlib.h>

// Use after free: acceder a memoria ya liberada.
// Verificar con:
//   gcc -g -O0 -Wall -Wextra -std=c11 03_use_after_free.c -o 03
//   valgrind ./03
//
// Valgrind reportará:
//   Invalid read of size 4
//   Address 0x... is 0 bytes inside a block of size 20 free'd

int main() {
  printf("=== Use after free ===\n\n");

  int *datos = malloc(5 * sizeof(int));
  if (datos == NULL) return 1;

  datos[0] = 42;
  datos[1] = 99;
  printf("Antes de free: datos[0]=%d, datos[1]=%d\n", datos[0], datos[1]);

  free(datos);
  printf("Memoria liberada con free().\n");

  // BUG: acceder después de free
  printf("Despues de free: datos[0]=%d\n", datos[0]);  // Use after free!

  // BUG: escribir después de free
  datos[1] = 777;  // Use after free (write)!
  printf("Escribimos datos[1]=%d despues de free!\n", datos[1]);

  printf("\nEste programa puede parecer funcionar porque\n");
  printf("la memoria aun no fue reutilizada. Pero es UB.\n");

  // Patrón correcto: asignar NULL después de free
  // free(datos);
  // datos = NULL;
  // if (datos != NULL) { ... }  // Seguro

  return 0;
}

// CORRECCIÓN: no usar datos después de free.
// Asignar datos = NULL inmediatamente después de free(datos).
