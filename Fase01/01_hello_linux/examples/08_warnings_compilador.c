#include <stdio.h>

/*
   Usa `gcc -Wall -Wextra 08_warnings_compilador.c`
   Notarás que el código COMPILA (puedes ejecutar a.out), pero GCC se quejará.
*/

int main() {
  // Variable declarada, pero nunca la usamos en el código
  int variable_fantasma = 42;

  printf("Soy un código que compila, pero arrastra olor a problemas.\n");
  return 0;
}
