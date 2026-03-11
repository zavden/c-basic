#include <stdio.h>
#include <stdlib.h>

// argc/argv en Wasm.
//
// Compilar nativo: gcc -Wall -std=c11 08_args_main.c -o 08
//                  ./08 hola mundo 42
//
// Compilar wasm:   emcc 08_args_main.c -o 08.html
//                  emrun 08.html -- hola mundo 42
//
// En el navegador, no hay línea de comandos. Pero puedes pasar
// argumentos con emrun usando -- o configurar Module.arguments
// en JavaScript.

int main(int argc, char *argv[]) {
  printf("=== argc/argv en WebAssembly ===\n\n");

  printf("argc = %d\n\n", argc);

  for (int i = 0; i < argc; i++) {
    printf("argv[%d] = \"%s\"\n", i, argv[i]);
  }

  // Si hay argumentos numéricos, procesarlos
  if (argc > 1) {
    printf("\n--- Procesando argumentos ---\n");
    int suma = 0;
    int numeros = 0;
    for (int i = 1; i < argc; i++) {
      int val = atoi(argv[i]);
      if (val != 0 || argv[i][0] == '0') {
        printf("  Numero: %d\n", val);
        suma += val;
        numeros++;
      } else {
        printf("  Texto: \"%s\"\n", argv[i]);
      }
    }
    if (numeros > 0) {
      printf("  Suma de numeros: %d\n", suma);
    }
  } else {
    printf("\nSin argumentos. Usa:\n");
    printf("  Nativo: ./08 hola mundo 42\n");
    printf("  Wasm:   emrun 08.html -- hola mundo 42\n");
  }

  return 0;
}
