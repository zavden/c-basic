// RETO 01: Mini wc (contar líneas, palabras y caracteres)
// Enunciado: Implementa un programa que lea un archivo de texto y cuente
// el número de líneas, palabras y caracteres (como el comando `wc` de Linux).
//
// REQUISITOS:
// - Recibir el nombre del archivo como argumento de línea de comandos (argv[1]).
//   Si no se proporciona, imprimir uso y salir.
// - Abrir el archivo con fopen("r"). Verificar NULL.
// - Leer carácter por carácter con fgetc.
// - Contar: líneas (\n), palabras (transiciones de espacio a no-espacio),
//   caracteres (todo lo leído).
// - Imprimir: "  LINEAS  PALABRAS  CARACTERES  archivo"
// - Cerrar el archivo.
// - Compilar con: gcc -Wall -Wextra -std=c11
//
// EJEMPLO:
//   $ echo -e "Hola mundo\nSegunda linea" > /tmp/test.txt
//   $ ./01_contar_lineas_palabras /tmp/test.txt
//     2  4  27  /tmp/test.txt
//
// BONUS: Si no se pasa argumento, leer de stdin (como wc sin argumentos).
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main(int argc, char *argv[]) {
  // TODO: Verificar argc
  // TODO: Abrir archivo
  // TODO: Contar líneas, palabras, caracteres con fgetc
  // TODO: Imprimir resultados
  // TODO: Cerrar archivo
  (void)argc;
  (void)argv;
  return 0;
}
