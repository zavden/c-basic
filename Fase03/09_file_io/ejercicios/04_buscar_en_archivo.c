// RETO 04: Buscar texto en un archivo (mini grep)
// Enunciado: Implementa un programa que busque un texto dentro de un archivo
// e imprima las líneas que lo contienen, con su número de línea.
//
// REQUISITOS:
// - Recibir como argumentos: argv[1] = texto a buscar, argv[2] = archivo.
// - Leer el archivo línea por línea con fgets.
// - Para cada línea, usar strstr para verificar si contiene el texto.
// - Imprimir: "  NUMERO_LINEA: contenido_de_la_linea" para cada coincidencia.
// - Al final, imprimir cuántas coincidencias se encontraron.
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// EJEMPLO:
//   $ ./04_buscar_en_archivo "fopen" 04_buscar_en_archivo.c
//     12: // - Leer el archivo línea por línea con fgets.
//   Encontradas: 1 coincidencias.
//
// BONUS: Añadir opción -i para búsqueda case-insensitive (convierte
// ambos strings a minúsculas antes de comparar con strstr).
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
  // TODO: Verificar argc (necesitas 2 argumentos)
  // TODO: Abrir archivo
  // TODO: Leer línea por línea, buscar con strstr
  // TODO: Imprimir coincidencias con número de línea
  // TODO: Imprimir total
  (void)argc;
  (void)argv;
  return 0;
}
