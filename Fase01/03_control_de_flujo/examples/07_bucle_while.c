#include <stdio.h>

int main() {
  // while: repite MIENTRAS la condición sea verdadera.
  // Si la condición es falsa desde el inicio, el cuerpo NUNCA se ejecuta.

  printf("=== Cuenta regresiva con while ===\n");
  int cuenta = 5;
  while (cuenta > 0) {
    printf("%d... ", cuenta);
    cuenta--;
  }
  printf("Despegue!\n");

  // Equivalencia: el for anterior como while
  printf("\n=== Sumar numeros del 1 al 100 ===\n");
  int suma = 0;
  int n = 1;
  while (n <= 100) {
    suma += n;
    n++;
  }
  printf("La suma de 1 a 100 = %d\n", suma); // 5050 (Gauss lo sabía)

  // Ejemplo práctico: encontrar cuántas veces cabe un divisor
  printf("\n=== Division por restas sucesivas ===\n");
  int dividendo = 47;
  int divisor = 7;
  int cociente = 0;
  int resto = dividendo;
  while (resto >= divisor) {
    resto -= divisor;
    cociente++;
  }
  printf("%d / %d = %d con resto %d\n", dividendo, divisor, cociente, resto);

  return 0;
}
