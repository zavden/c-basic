// RETO 05: Liberación Segura de Múltiples Bloques
// Enunciado: Crea un programa que reserve 5 bloques de memoria de distintos
// tamaños, los use, y luego los libere TODOS correctamente usando el
// patrón seguro (free + NULL).
//
// REQUISITOS:
// - Reservar 5 bloques con malloc (distintos tamaños: 10, 50, 100, 200, 500 ints).
// - Si CUALQUIER reserva falla, liberar los que ya se reservaron e imprimir error.
// - Llenar cada bloque con algún dato (ej: el primer elemento = tamaño del bloque).
// - Imprimir un resumen: dirección y tamaño de cada bloque.
// - Liberar todos al final con el patrón: free(ptr); ptr = NULL;
// - Verificar que todos los punteros son NULL después de liberar.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// BONUS: Implementa la macro FREE_SAFE y úsala:
//   #define FREE_SAFE(p) do { free(p); (p) = NULL; } while(0)
//
// BONUS 2: Usa el patrón goto cleanup para manejar errores de reserva.
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <stdlib.h>

int main() {
  // TODO: Implementa aquí
  return 0;
}
