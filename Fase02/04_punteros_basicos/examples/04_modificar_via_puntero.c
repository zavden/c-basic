#include <stdio.h>

int main() {
  // Desreferenciar para ESCRIBIR: *ptr = valor
  // Modifica el dato original SIN mencionar la variable por nombre.

  int x = 10;
  int *ptr = &x;

  printf("=== Antes de modificar ===\n");
  printf("x    = %d\n", x);
  printf("*ptr = %d\n", *ptr);

  // Modificar a través del puntero
  *ptr = 99;

  printf("\n=== Despues de *ptr = 99 ===\n");
  printf("x    = %d  (cambio sin tocar 'x' directamente!)\n", x);
  printf("*ptr = %d\n", *ptr);

  // Podemos operar aritméticamente también
  *ptr += 1;   // Equivale a: x += 1
  printf("\nDespues de *ptr += 1:  x = %d\n", x);

  *ptr *= 2;   // Equivale a: x *= 2
  printf("Despues de *ptr *= 2:  x = %d\n", x);

  (*ptr)++;    // Equivale a: x++. Los paréntesis son necesarios
  printf("Despues de (*ptr)++:   x = %d\n", x);

  // OJO: *ptr++ es DIFERENTE a (*ptr)++
  // *ptr++   -> primero usa *ptr, luego avanza ptr (aritmética de punteros)
  // (*ptr)++ -> incrementa el VALOR apuntado
  // Por ahora, siempre usa (*ptr)++ si quieres incrementar el valor.

  // Redirigir el puntero a otra variable
  printf("\n=== Redirigir el puntero ===\n");
  int y = 500;
  ptr = &y;    // Ahora ptr apunta a 'y', ya no a 'x'

  printf("*ptr ahora = %d (apunta a y)\n", *ptr);
  printf("x sigue siendo = %d\n", x);

  *ptr = 777;
  printf("Despues de *ptr = 777: y = %d, x = %d\n", y, x);

  return 0;
}
