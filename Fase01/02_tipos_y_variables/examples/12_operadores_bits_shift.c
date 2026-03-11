#include <stdio.h>

int main() {
  // << (shift left): mueve bits a la izquierda = multiplica por 2^n
  // >> (shift right): mueve bits a la derecha = divide entre 2^n

  printf("=== Shift Izquierdo (<<) ===\n");
  int x = 1;  // Binario: 0001
  printf("1 << 0 = %d  (0001 -> 0001)\n", x << 0);  // 1
  printf("1 << 1 = %d  (0001 -> 0010)\n", x << 1);  // 2
  printf("1 << 2 = %d  (0001 -> 0100)\n", x << 2);  // 4
  printf("1 << 3 = %d  (0001 -> 1000)\n", x << 3);  // 8

  printf("\n=== Shift Derecho (>>) ===\n");
  int y = 16;  // Binario: 10000
  printf("16 >> 0 = %d  (10000 -> 10000)\n", y >> 0);  // 16
  printf("16 >> 1 = %d   (10000 -> 01000)\n", y >> 1);  // 8
  printf("16 >> 2 = %d   (10000 -> 00100)\n", y >> 2);  // 4
  printf("16 >> 3 = %d   (10000 -> 00010)\n", y >> 3);  // 2
  printf("16 >> 4 = %d   (10000 -> 00001)\n", y >> 4);  // 1

  // Patrón clásico: definir flags con shifts
  // Cada flag ocupa exactamente 1 bit distinto
  printf("\n=== Definiendo flags con << ===\n");
  int FLAG_A = 1 << 0;  // 0001 = 1
  int FLAG_B = 1 << 1;  // 0010 = 2
  int FLAG_C = 1 << 2;  // 0100 = 4
  int FLAG_D = 1 << 3;  // 1000 = 8

  printf("FLAG_A = %d\n", FLAG_A);
  printf("FLAG_B = %d\n", FLAG_B);
  printf("FLAG_C = %d\n", FLAG_C);
  printf("FLAG_D = %d\n", FLAG_D);

  // Combinar A + C + D en una sola variable
  int opciones = FLAG_A | FLAG_C | FLAG_D;  // 0001 | 0100 | 1000 = 1101 = 13
  printf("\nopciones (A|C|D) = %d\n", opciones);

  return 0;
}
