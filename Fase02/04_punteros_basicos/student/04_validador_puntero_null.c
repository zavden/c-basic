// RETO 04: Validador de Puntero NULL
// Enunciado: Crea una función llamada 'incrementar_seguro' que reciba un
// puntero a int y le sume 1 al valor apuntado, PERO que primero verifique
// que el puntero no sea NULL. Si es NULL, imprime un mensaje de error.
//
// Prototipo:
//   int incrementar_seguro(int *ptr);
//   // Retorna 1 si tuvo éxito, 0 si ptr era NULL.
//
// REQUISITOS:
// - Si ptr es NULL, imprimir "Error: puntero nulo" y retornar 0.
// - Si ptr es válido, incrementar *ptr en 1 y retornar 1.
// - En main, probar con:
//   a) Un puntero válido (debe funcionar e incrementar).
//   b) Un puntero NULL (debe imprimir el error y no crashear).
// - Usa el valor de retorno para saber si la operación fue exitosa.
// - BONUS: Crea también 'asignar_seguro(int *ptr, int valor)' que asigne
//   un valor solo si el puntero no es NULL.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// NOTA: Este patrón de "verificar antes de usar" es la base de toda
// programación defensiva en C. Todas las funciones profesionales lo usan.
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main() {
  // TODO: Implementa incrementar_seguro y pruébalo aquí
  return 0;
}
