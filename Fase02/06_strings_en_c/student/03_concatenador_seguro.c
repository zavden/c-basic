// RETO 03: Concatenador Seguro
// Enunciado: Crea una función que una nombre y apellido en un buffer de
// resultado, usando SOLO snprintf (no strcpy ni strcat).
//
// Prototipo:
//   int unir_nombre(char *resultado, int tamano,
//                   const char *nombre, const char *apellido);
//   // Retorna 1 si el nombre completo cabe, 0 si fue truncado.
//
// Ejemplo:
//   unir_nombre(buf, sizeof(buf), "Ana", "Garcia")
//   -> buf = "Ana Garcia", retorna 1
//
// REQUISITOS:
// - Usa snprintf para formatear: "%s %s"
// - Verifica si el resultado fue truncado (compara el retorno de snprintf
//   con el tamaño del buffer).
// - Prueba con:
//   a) Buffer grande (cabe todo) -> retorna 1
//   b) Buffer pequeño (se trunca) -> retorna 0
// - Imprime el resultado y si fue truncado o no.
// - BONUS: Crea una versión que una nombre, segundo nombre y apellido:
//   "Ana Maria Garcia"
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main() {
  // TODO: Implementa unir_nombre y pruébalo aquí
  return 0;
}
