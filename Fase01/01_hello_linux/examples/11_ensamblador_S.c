#include <stdio.h>

/*
   Compila esto usando: gcc -S 11_ensamblador_S.c
   Esto no generará un binario, sino un archivo '11_ensamblador_S.s'.
   Abre ese archivo `.s` (es puro texto). Verás las instrucciones MOV, LEAQ,
   CALL. Eso es lo que el procesador ejecuta; C es solo una capa amigable por
   encima.
*/

int main() {
  printf("Traducción a Ensamblador.\n");
  return 0;
}
