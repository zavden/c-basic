// RETO 03: Crear scripts build.sh y run.sh
// Enunciado: Tienes un proyecto con CMakeLists.txt ya listo.
// Crea scripts de Bash para automatizar la compilación y ejecución.
//
// REQUISITOS:
// - build.sh:
//   * Shebang #!/bin/bash
//   * set -e (salir si falla un comando)
//   * Aceptar argumento $1 para BUILD_TYPE (Debug o Release, default: Debug)
//   * cmake -B build -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
//   * cmake --build build
//   * Imprimir mensaje de éxito
//
// - run.sh:
//   * Shebang #!/bin/bash
//   * set -e
//   * Llamar a ./build.sh si build/ no existe
//   * Ejecutar ./build/gestor pasando "$@" como argumentos
//
// - clean.sh:
//   * rm -rf build/
//
// - Hacer ejecutables: chmod +x build.sh run.sh clean.sh
//
// BONUS: Crear valgrind_check.sh que compile en Debug y ejecute con
// valgrind --leak-check=full

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char nombre[50];
  int completada;
} Tarea;

int main(int argc, char *argv[]) {
  printf("=== Gestor de Tareas ===\n\n");

  Tarea tareas[] = {
    {"Crear build.sh", 0},
    {"Crear run.sh", 0},
    {"Crear clean.sh", 0},
    {"Hacer chmod +x", 0},
    {"Probar ./run.sh", 0},
  };
  int n = sizeof(tareas) / sizeof(tareas[0]);

  if (argc > 1 && strcmp(argv[1], "--completar") == 0) {
    for (int i = 0; i < n; i++) tareas[i].completada = 1;
  }

  for (int i = 0; i < n; i++) {
    printf("  [%s] %s\n", tareas[i].completada ? "x" : " ", tareas[i].nombre);
  }

  printf("\nArgumentos: %d\n", argc);
  for (int i = 0; i < argc; i++) {
    printf("  argv[%d] = \"%s\"\n", i, argv[i]);
  }

  return 0;
}
