#include <stdio.h>

int main() {
  printf(
      "Cuando mi programa termina sin errores (felicidad), devuelvo cero.\n");
  printf(
      "En Linux, puedes correr este programa y enseguida escribir: echo $?\n");
  printf("Verás un 0 en tu terminal.\n");

  // El SO asume que 0 = OK. Cualquier otra cosa (ej. 1, 137, 255) significa que
  // algo grave falló.
  return 0;
}
