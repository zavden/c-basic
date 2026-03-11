// RETO 03: Invertir un Array In-Place
// Enunciado: Crea una función que invierta un array de enteros "in-place"
// (sin usar un segundo array). El primer elemento pasa al final, el segundo
// al penúltimo, etc.
//
// Prototipo:
//   void invertir(int *arr, int n);
//
// Ejemplo:
//   Antes:  {1, 2, 3, 4, 5}
//   Después: {5, 4, 3, 2, 1}
//
// REQUISITOS:
// - Usa dos punteros: uno al inicio, otro al final. Intercambia y avanza
//   ambos hacia el centro.
// - NO uses un array auxiliar. Solo una variable temporal para el swap.
// - Imprime el array antes y después de invertir.
// - Prueba con un array de longitud par e impar.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// PISTA:
//   int *izq = arr;
//   int *der = arr + n - 1;
//   while (izq < der) { swap; izq++; der--; }
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main() {
  // TODO: Implementa invertir y pruébalo aquí
  return 0;
}
