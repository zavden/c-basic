#include <stdio.h>
#include <stdlib.h>

int main() {
  // malloc reserva bytes en el heap y devuelve un puntero.
  // La memoria NO está inicializada (contiene basura).

  // Reservar espacio para UN entero
  int *ptr = malloc(sizeof(int));

  // SIEMPRE verificar que no devolvió NULL
  if (ptr == NULL) {
    printf("Error: no se pudo reservar memoria\n");
    return 1;
  }

  // Ahora puedo usar la memoria
  *ptr = 42;
  printf("=== malloc basico ===\n");
  printf("Valor: *ptr = %d\n", *ptr);
  printf("Direccion: ptr = %p\n", (void *)ptr);
  printf("Tamano reservado: %zu bytes\n", sizeof(int));

  // Modificar el valor
  *ptr = 100;
  printf("Nuevo valor: *ptr = %d\n", *ptr);

  // Liberar la memoria cuando termines
  free(ptr);
  ptr = NULL;  // Buena práctica: evitar dangling pointer

  // Reservar otros tipos
  printf("\n=== malloc con distintos tipos ===\n");

  double *pd = malloc(sizeof(double));
  if (pd == NULL) return 1;
  *pd = 3.14159;
  printf("double: *pd = %f (%zu bytes)\n", *pd, sizeof(double));
  free(pd);
  pd = NULL;

  char *pc = malloc(sizeof(char));
  if (pc == NULL) return 1;
  *pc = 'X';
  printf("char: *pc = '%c' (%zu bytes)\n", *pc, sizeof(char));
  free(pc);
  pc = NULL;

  // Diferencia vs stack
  printf("\n=== Stack vs Heap ===\n");
  int stack_var = 7;
  int *heap_var = malloc(sizeof(int));
  if (heap_var == NULL) return 1;
  *heap_var = 7;

  printf("stack_var en %p (stack)\n", (void *)&stack_var);
  printf("heap_var  en %p (heap)\n", (void *)heap_var);
  printf("(Nota: las direcciones del heap suelen ser muy diferentes a las del stack)\n");

  free(heap_var);
  heap_var = NULL;

  return 0;
}
