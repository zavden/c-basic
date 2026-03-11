// RETO 05: Aplicar Operaciones con Callbacks
// Enunciado: Crea una función "transformar" que reciba un array de enteros,
// su tamaño, y un puntero a función que defina QUÉ transformación aplicar
// a cada elemento.
//
// Prototipo:
//   typedef int (*Transformacion)(int);
//   void transformar(int *arr, int n, Transformacion func);
//
// Luego crea estas funciones de transformación:
//   int duplicar(int x);       // retorna x * 2
//   int negar(int x);          // retorna -x
//   int cuadrado(int x);       // retorna x * x
//
// REQUISITOS:
// - Usa typedef para el tipo del puntero a función.
// - transformar() aplica func(arr[i]) a cada elemento y guarda el resultado.
// - En main:
//   1. Declara un array {1, 2, 3, 4, 5}
//   2. Imprime el array original
//   3. Aplica transformar con 'duplicar', imprime
//   4. Aplica transformar con 'negar', imprime
//   5. Reinicia el array y aplica 'cuadrado', imprime
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main() {
  // TODO: Implementa transformar con callbacks y pruébalo aquí
  return 0;
}
