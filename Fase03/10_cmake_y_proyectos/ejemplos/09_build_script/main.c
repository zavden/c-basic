#include <stdio.h>

// Este programa se compila con build.sh y se ejecuta con run.sh.
// Los scripts automatizan los pasos de cmake.

int main(int argc, char *argv[]) {
  printf("=== Compilado con build.sh ===\n\n");

  printf("Argumentos recibidos: %d\n", argc);
  for (int i = 0; i < argc; i++) {
    printf("  argv[%d] = \"%s\"\n", i, argv[i]);
  }

  printf("\nEste programa fue compilado y ejecutado por scripts de Bash.\n");
  printf("Ver build.sh y run.sh para los detalles.\n");

  return 0;
}
