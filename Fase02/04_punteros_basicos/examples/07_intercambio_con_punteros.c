#include <stdio.h>

// El clásico swap: imposible sin punteros en C.
// En Python: a, b = b, a (trivial)
// En C: necesitas una función con punteros.

void swap(int *a, int *b) {
  int temp = *a;  // Guarda el valor de a
  *a = *b;        // Copia el valor de b en a
  *b = temp;      // Copia el valor guardado en b
}

int main() {
  int x = 10, y = 20;

  printf("Antes del swap: x = %d, y = %d\n", x, y);
  swap(&x, &y);
  printf("Despues del swap: x = %d, y = %d\n\n", x, y);

  // Paso a paso en memoria:
  // 1. swap recibe: a = &x (dirección de x), b = &y (dirección de y)
  // 2. temp = *a   -> temp = 10 (lee el valor en la dirección de x)
  // 3. *a = *b     -> x = 20 (escribe el valor de y en la dirección de x)
  // 4. *b = temp   -> y = 10 (escribe temp en la dirección de y)

  // ¿Por qué no funciona sin punteros?
  printf("=== Por que sin punteros no funciona ===\n");

  // swap_mal copia los valores: a=10, b=20
  // Los intercambia: a=20, b=10
  // Pero a y b son COPIAS locales -> x y y no cambian
  // Por eso necesitamos &x y &y: para que la función acceda a los originales.

  // Swap con doubles, chars... funciona igual
  double d1 = 3.14, d2 = 2.72;
  printf("\nDoubles antes: d1 = %.2f, d2 = %.2f\n", d1, d2);
  // Para doubles necesitaríamos void swap_double(double *a, double *b)
  // o usar void* (genéricos). Lo veremos más adelante.
  double temp = d1;
  d1 = d2;
  d2 = temp;
  printf("Doubles despues: d1 = %.2f, d2 = %.2f\n", d1, d2);

  return 0;
}
