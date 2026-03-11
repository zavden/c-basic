#include <stdio.h>

int main() {
  // scanf es el equivalente de input() en Python, pero necesita:
  // 1. Saber QUÉ TIPO leer (%d, %f, etc.)
  // 2. Saber DÓNDE guardarlo (dirección de memoria con &)

  int edad;
  printf("Escribe tu edad: ");
  scanf("%d", &edad);
  // &edad = "la dirección de memoria donde vive 'edad'"
  // Sin el &, scanf no sabría dónde escribir y el programa crashearía.

  printf("Tienes %d anios.\n\n", edad);

  // Leyendo un float
  float altura;
  printf("Escribe tu altura en metros (ej: 1.70): ");
  scanf("%f", &altura);
  printf("Mides %.2f metros.\n\n", altura);

  // Leyendo múltiples valores de una vez
  int a, b;
  printf("Escribe dos numeros enteros separados por espacio: ");
  scanf("%d %d", &a, &b);
  printf("Leido: a = %d, b = %d\n", a, b);
  printf("Suma: %d + %d = %d\n", a, b, a + b);

  return 0;
}
