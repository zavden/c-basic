// RETO 03: Redimensionar una Lista con realloc
// Enunciado: Implementa un programa que lea números del usuario uno a uno
// hasta que escriba -1. Usa realloc para ir agrandando el array dinámico
// conforme se añaden elementos (empieza con capacidad 2 y duplica cuando
// se llene).
//
// REQUISITOS:
// - Empezar con capacidad = 2 (malloc de 2 ints).
// - Cada vez que el array se llena, duplicar la capacidad con realloc.
// - Usar variable temporal con realloc (nunca arr = realloc(arr, ...)).
// - Imprimir un mensaje cada vez que se redimensiona.
// - Al terminar (usuario escribe -1), imprimir todos los números guardados.
// - Liberar la memoria al final.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// Ejemplo:
//   Escribe numeros (-1 para terminar):
//   > 10
//   > 20
//   > 30     <- [realloc: 2 -> 4]
//   > 40
//   > 50     <- [realloc: 4 -> 8]
//   > -1
//   Numeros: 10 20 30 40 50 (5 elementos, capacidad 8)
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <stdlib.h>

int main() {
  // TODO: Implementa aquí
  return 0;
}
