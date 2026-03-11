#include <stdio.h>

int main() {
  // El operador ternario condensa un if/else en UNA línea.
  // Sintaxis: condicion ? valor_si_verdadero : valor_si_falso
  // En Python: valor_si_verdadero if condicion else valor_si_falso

  int edad = 20;

  // Sin ternario (4 líneas):
  // if (edad >= 18) {
  //     printf("Mayor\n");
  // } else {
  //     printf("Menor\n");
  // }

  // Con ternario (1 línea):
  printf("Eres %s de edad.\n", edad >= 18 ? "mayor" : "menor");

  // Asignar un valor según condición
  int x = 10;
  int absoluto = (x >= 0) ? x : -x;
  printf("|%d| = %d\n", x, absoluto);

  x = -7;
  absoluto = (x >= 0) ? x : -x;
  printf("|%d| = %d\n", x, absoluto);

  // Elegir el mayor de dos números
  int a = 15, b = 23;
  int mayor = (a > b) ? a : b;
  printf("\nEl mayor entre %d y %d es: %d\n", a, b, mayor);

  // No abuses: si la expresión es compleja, usa un if normal.
  // El ternario es para casos simples y legibles.

  return 0;
}
