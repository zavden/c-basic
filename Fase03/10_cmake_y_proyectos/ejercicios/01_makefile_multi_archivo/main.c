// RETO 01: Makefile para proyecto multi-archivo
// Enunciado: Tienes 3 archivos fuente y sus headers.
// Crea un Makefile que los compile con compilación separada.
//
// REQUISITOS:
// - Compilar cada .c a .o por separado (regla de patrón %.o: %.c).
// - Enlazar todos los .o en un ejecutable llamado "calculadora".
// - Variables: CC, CFLAGS (-Wall -Wextra -std=c11), BIN, SRC, OBJ.
// - Targets: all, clean (.PHONY).
// - Dependencias de headers: si calc.h cambia, recompilar lo necesario.
// - Compilar con: make
//
// ARCHIVOS PROPORCIONADOS:
//   main.c      — usa calc.h y display.h
//   calc.h/c    — funciones: sumar, restar, multiplicar, dividir
//   display.h/c — funciones: mostrar_resultado, mostrar_menu
//
// BONUS: Agregar target "run" que compile y ejecute.

#include <stdio.h>
#include "calc.h"
#include "display.h"

int main() {
  mostrar_menu();

  printf("\n=== Calculadora ===\n");
  mostrar_resultado("10 + 3", sumar(10, 3));
  mostrar_resultado("10 - 3", restar(10, 3));
  mostrar_resultado("10 * 3", multiplicar(10, 3));
  mostrar_resultado("10 / 3", dividir(10, 3));

  return 0;
}
