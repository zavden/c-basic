#include <stdio.h>

/*
   Compila esto usando: gcc -E 10_preprocesador_E.c > output.txt
   Luego abre output.txt con `nano output.txt` o `less output.txt`.
   Verás que el compilador ha copiado literalmente ¡miles de líneas de código!
   Todo eso es la librería estándar de `stdio.h` (Standard Input Output)
   insertada acá.
*/

int main() {
  printf("Fase de Pre-procesamiento de C\n");
  return 0;
}
