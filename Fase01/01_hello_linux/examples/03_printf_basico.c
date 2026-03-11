#include <stdio.h>

int main() {
  printf("El comando printf NO pone un enter al final automáticamente.\n");
  printf("Si escribo esto ");
  printf("y luego esto, queda todo en la misma línea.");
  printf("\nPero si uso un escape de nueva línea, se rompe y baja.\n");
  return 0;
}
