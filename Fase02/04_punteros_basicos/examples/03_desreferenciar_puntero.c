#include <stdio.h>

int main() {
  // Desreferenciar = usar * para LEER el valor en la dirección apuntada.
  // Es "seguir la flecha" del puntero hasta llegar al dato.

  int x = 42;
  int *ptr = &x;

  // LEER el valor a través del puntero
  printf("Leyendo con *ptr:\n");
  printf("  x    = %d\n", x);       // Acceso directo: 42
  printf("  *ptr = %d\n", *ptr);    // Acceso vía puntero: 42 (mismo valor)

  // Ambas formas acceden al MISMO dato en memoria.
  // Es como tener dos llaves para la misma puerta.

  // Con distintos tipos
  double pi = 3.14159;
  double *ptr_pi = &pi;
  printf("\npi     = %f\n", pi);
  printf("*ptr_pi = %f\n", *ptr_pi);

  char letra = 'Z';
  char *ptr_letra = &letra;
  printf("\nletra      = '%c'\n", letra);
  printf("*ptr_letra = '%c'\n", *ptr_letra);

  // Verificación: *(&x) siempre es x
  // & y * son operaciones INVERSAS
  printf("\n=== & y * son inversos ===\n");
  printf("x        = %d\n", x);
  printf("*(&x)    = %d  (dirección de x -> desreferenciar -> valor)\n",
         *(&x));
  printf("&(*ptr)  = %p  (desreferenciar ptr -> dirección -> de vuelta)\n",
         (void *)&(*ptr));
  printf("&x       = %p  (la misma dirección)\n", (void *)&x);

  return 0;
}
