// RETO 01: Adivina el Número
// Enunciado: El programa genera un número aleatorio entre 1 y 100. El usuario
// debe adivinar el número. Después de cada intento, el programa indica si el
// número secreto es MAYOR o MENOR que el intento. El juego termina cuando
// el usuario adivina.
//
// HERRAMIENTAS NECESARIAS:
// - #include <stdlib.h> para rand() y srand()
// - #include <time.h> para time()
// - srand(time(NULL)); al inicio de main para semilla aleatoria
// - int secreto = rand() % 100 + 1; para generar entre 1 y 100
// - Un bucle while o do-while que pida intentos con scanf
// - Condicionales if/else if/else para comparar
// - Un contador de intentos para mostrar al final
//
// REQUISITOS:
// - Imprime "Mayor!" o "Menor!" según corresponda.
// - Al adivinar, imprime el número de intentos que tomó.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // TODO: Implementa el juego aquí
  return 0;
}
