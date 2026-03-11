#include <stdio.h>
#include "15_include_guards.h"

// DEFINICIONES de las funciones declaradas en el .h
int sumar(int a, int b) {
  return a + b;
}

int restar(int a, int b) {
  return a - b;
}

double area_circulo(double radio) {
  return PI_APROX * radio * radio;
}

/*
   Este ejemplo demuestra compilación multi-archivo.
   Para compilar, necesitas pasar AMBOS archivos .c al compilador:

   gcc -Wall -Wextra -std=c11 15_include_guards.c 15_include_guards_main.c -o include_guards

   Pero como este es un ejemplo introductorio y no tenemos un main separado,
   incluimos main aquí mismo para simplicidad.
   En el mundo real, main.c y utils.c serían archivos separados.
*/

int main() {
  printf("=== Compilacion multi-archivo ===\n");
  printf("Version del modulo: %d\n\n", MATEMATICAS_VERSION);

  printf("sumar(10, 5)  = %d\n", sumar(10, 5));
  printf("restar(10, 5) = %d\n", restar(10, 5));

  double radio = 3.0;
  printf("\nArea del circulo con radio %.1f = %.4f\n", radio,
         area_circulo(radio));

  // El include guard previene problemas si el header se incluye
  // múltiples veces (cosa que pasa en proyectos grandes con muchos .h)
  // Sin el guard, habría errores de "redefinición" de las funciones.

  return 0;
}
