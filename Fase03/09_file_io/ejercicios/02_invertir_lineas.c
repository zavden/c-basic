// RETO 02: Invertir líneas de un archivo
// Enunciado: Lee un archivo de texto y escribe otro archivo con las líneas
// en orden inverso (la última línea primero, la primera al final).
//
// REQUISITOS:
// - Recibir archivo de entrada y salida como argv[1] y argv[2].
// - Leer todas las líneas del archivo de entrada a un array de strings
//   (usa malloc para cada línea).
// - Escribir las líneas en orden inverso al archivo de salida.
// - Liberar toda la memoria al final.
// - Verificar todos los fopen, malloc, etc.
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// EJEMPLO:
//   Entrada:         Salida:
//   "Linea 1\n"      "Linea 3\n"
//   "Linea 2\n"      "Linea 2\n"
//   "Linea 3\n"      "Linea 1\n"
//
// BONUS: Manejar archivos con más de 1000 líneas usando realloc
// para crecer el array dinámicamente.
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // TODO: Verificar argc (necesitas 2 argumentos)
  // TODO: Abrir entrada para lectura
  // TODO: Leer todas las líneas a un array dinámico
  // TODO: Abrir salida para escritura
  // TODO: Escribir líneas en orden inverso
  // TODO: Liberar memoria y cerrar archivos
  (void)argc;
  (void)argv;
  return 0;
}
