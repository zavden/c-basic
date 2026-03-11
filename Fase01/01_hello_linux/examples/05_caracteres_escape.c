#include <stdio.h>

int main() {
  printf("Normalmente, una barra invertida \\ o unas comillas \" asustan al "
         "compilador.\n");

  // Para usar ciertas literales debes usar secuencias de escape:
  printf("Esto es una tabulacion:\t[Espacio]\n");
  printf("He leido el libro \"El Lenguaje de Programacion C\"\n");
  printf("Mi ruta en Windows seria: C:\\\\Carpeta\\\\CBasic\n");

  return 0;
}
