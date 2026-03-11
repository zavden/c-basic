#include <stdio.h>

int main() {
  // En Python: if/else con indentación
  // En C: if/else con paréntesis en la condición y llaves para el bloque

  int edad = 20;

  if (edad >= 18) {
    printf("Eres mayor de edad.\n");
  } else {
    printf("Eres menor de edad.\n");
  }

  // else if (en Python es 'elif')
  int nota = 75;
  printf("\nNota: %d -> ", nota);

  if (nota >= 90) {
    printf("Sobresaliente\n");
  } else if (nota >= 70) {
    printf("Notable\n");
  } else if (nota >= 50) {
    printf("Aprobado\n");
  } else {
    printf("Reprobado\n");
  }

  // Recuerda: en C, 0 es falso, cualquier otra cosa es verdadero
  int vidas = 3;
  if (vidas) {
    printf("\nTienes %d vidas. Sigues jugando.\n", vidas);
  }

  int game_over = 0;
  if (!game_over) {
    printf("El juego continua (game_over es 0 = falso, !0 = verdadero).\n");
  }

  return 0;
}
