#include <stdio.h>

int main() {
  // switch compara una variable contra constantes enteras.
  // Similar al match/case de Python 3.10+ pero solo con enteros.

  int dia = 3;

  printf("Dia %d es: ", dia);

  switch (dia) {
    case 1:
      printf("Lunes\n");
      break;
    case 2:
      printf("Martes\n");
      break;
    case 3:
      printf("Miercoles\n");
      break;
    case 4:
      printf("Jueves\n");
      break;
    case 5:
      printf("Viernes\n");
      break;
    case 6:
      printf("Sabado\n");
      break;
    case 7:
      printf("Domingo\n");
      break;
    default:
      printf("Dia invalido\n");
      break;
  }

  // switch también funciona con char (es un entero internamente)
  char letra = 'B';
  printf("\nLetra '%c': ", letra);

  switch (letra) {
    case 'A':
      printf("Primera del abecedario\n");
      break;
    case 'B':
      printf("Segunda del abecedario\n");
      break;
    case 'C':
      printf("Tercera del abecedario\n");
      break;
    default:
      printf("Otra letra\n");
      break;
  }

  return 0;
}
