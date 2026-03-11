// RETO 02: Buscar el Máximo con Punteros
// Enunciado: Crea una función que reciba un array y su tamaño, y encuentre
// el valor máximo recorriéndolo con un PUNTERO (no con índice [i]).
//
// Prototipo:
//   int buscar_maximo(const int *arr, int n);
//
// REQUISITOS:
// - Usa un puntero que avance con ptr++ para recorrer el array.
// - NO uses arr[i] dentro de la función; usa *ptr y ptr++.
// - Puedes comparar el puntero con arr + n para saber cuándo parar.
// - En main, prueba con al menos 2 arrays y muestra el resultado.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// PISTA:
//   const int *ptr = arr;
//   const int *fin = arr + n;
//   while (ptr < fin) { ... ptr++; }
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main() {
  // TODO: Implementa buscar_maximo con punteros y pruébalo aquí
  return 0;
}
