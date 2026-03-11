// RETO 04: String en el Heap
// Enunciado: Lee una palabra del usuario con fgets, luego crea una copia
// exacta en el heap (con malloc + strcpy) y demuestra que la copia es
// independiente del buffer original.
//
// REQUISITOS:
// - Usar un buffer local char[100] para leer con fgets.
// - Quitar el \n con strcspn.
// - Reservar exactamente strlen + 1 bytes en el heap con malloc.
// - Copiar con strcpy.
// - Demostrar independencia: modificar la copia y mostrar que el original
//   no cambia.
// - Liberar la memoria al final.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// BONUS: Lee varias palabras y almacénalas en un char** (array de strings
// en el heap, como en el ejemplo 12).
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // TODO: Implementa aquí
  return 0;
}
