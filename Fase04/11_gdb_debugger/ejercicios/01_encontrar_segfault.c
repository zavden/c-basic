// RETO 01: Encontrar la línea del segfault con GDB
//
// Este programa CRASHEA. Tu tarea:
// 1. Compilar con: gcc -g -O0 -Wall -Wextra -std=c11 01_encontrar_segfault.c -o 01_encontrar_segfault
// 2. Ejecutar en GDB: gdb ./01_encontrar_segfault
// 3. (gdb) run
// 4. Cuando crashea: (gdb) bt
// 5. Identificar la línea exacta y la variable que causa el crash
// 6. Inspeccionar: (gdb) print <variable sospechosa>
// 7. Escribir la corrección como comentario al final del archivo
//
// PISTAS:
// - El bt te dice la función y línea exacta
// - Revisa los argumentos de cada frame
// - Un puntero con valor 0x0 es NULL

#include <stdio.h>
#include <string.h>

typedef struct {
  char nombre[50];
  int *calificaciones;
  int num_calificaciones;
} Alumno;

float promedio_alumno(Alumno *a) {
  int suma = 0;
  for (int i = 0; i < a->num_calificaciones; i++) {
    suma += a->calificaciones[i];
  }
  return (float)suma / a->num_calificaciones;
}

void imprimir_reporte(Alumno *alumnos, int n) {
  for (int i = 0; i < n; i++) {
    float prom = promedio_alumno(&alumnos[i]);
    printf("  %s: promedio = %.2f\n", alumnos[i].nombre, prom);
  }
}

int main() {
  printf("=== Encontrar el segfault ===\n\n");

  int notas_ana[] = {9, 8, 10, 7};
  int notas_pedro[] = {6, 7, 8, 9};

  Alumno grupo[] = {
    {"Ana Garcia", notas_ana, 4},
    {"Pedro Lopez", notas_pedro, 4},
    {"Maria Torres", NULL, 3},  // BUG: calificaciones es NULL
  };
  int n = sizeof(grupo) / sizeof(grupo[0]);

  imprimir_reporte(grupo, n);

  printf("\nReporte completo.\n");
  return 0;
}

// TODO: Después de depurar con GDB, escribe aquí:
// 1. ¿En qué línea crasheó?
//    Respuesta: ___
// 2. ¿Qué variable causó el crash y por qué?
//    Respuesta: ___
// 3. ¿Cómo lo corregirías?
//    Respuesta: ___
