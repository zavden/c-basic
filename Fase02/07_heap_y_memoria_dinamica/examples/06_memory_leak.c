#include <stdio.h>
#include <stdlib.h>

// Un memory leak ocurre cuando reservas memoria y NUNCA la liberas.
// Los bytes quedan "perdidos" hasta que el programa termina.
// Si la función se llama muchas veces, la memoria crece sin parar.

void funcion_con_leak(void) {
  int *datos = malloc(1000 * sizeof(int));
  if (datos == NULL) return;

  datos[0] = 42;  // Usar la memoria...

  // return SIN free(datos)
  // Los 4000 bytes quedan reservados pero ya nadie tiene el puntero.
  // Es imposible liberarlos: se perdieron para siempre.
  return;

  // CORRECCIÓN: añadir antes del return:
  // free(datos);
}

void funcion_sin_leak(void) {
  int *datos = malloc(1000 * sizeof(int));
  if (datos == NULL) return;

  datos[0] = 42;

  free(datos);  // CORRECTO: siempre liberar antes de perder el puntero
  datos = NULL;
}

int main() {
  printf("=== Demostración de memory leaks ===\n\n");

  // Leak 1: Olvidar free en una función
  printf("--- Leak 1: Olvidar free ---\n");
  printf("funcion_con_leak() reserva 4000 bytes y no los libera.\n");
  printf("Si se llama 1000 veces: 4 MB perdidos.\n\n");
  // funcion_con_leak();  // Descomentar para ver el leak con Valgrind

  // Leak 2: Sobrescribir el puntero sin liberar primero
  printf("--- Leak 2: Sobrescribir puntero ---\n");
  int *ptr = malloc(100 * sizeof(int));
  if (ptr == NULL) return 1;
  printf("ptr = %p (100 ints reservados)\n", (void *)ptr);

  // MAL: sobrescribir ptr sin liberar primero
  // ptr = malloc(200 * sizeof(int));
  // Ahora los 100 ints originales están PERDIDOS: no hay forma de liberar.

  // BIEN: liberar antes de reasignar
  free(ptr);
  ptr = malloc(200 * sizeof(int));
  if (ptr == NULL) return 1;
  printf("ptr = %p (reasignado correctamente: liberamos primero)\n\n",
         (void *)ptr);
  free(ptr);
  ptr = NULL;

  // Leak 3: Salir de un bucle sin liberar
  printf("--- Leak 3: Break/return sin liberar ---\n");
  printf("  for (...) {\n");
  printf("    int *p = malloc(...);\n");
  printf("    if (error) break;  // p queda sin liberar!\n");
  printf("  }\n");
  printf("  Solucion: liberar ANTES del break/return.\n\n");

  // Cómo detectar leaks: Valgrind
  printf("=== Detectar leaks con Valgrind ===\n");
  printf("  gcc -g -Wall programa.c -o programa\n");
  printf("  valgrind --leak-check=full ./programa\n\n");
  printf("Valgrind reporta cada bloque no liberado con:\n");
  printf("  - Cuantos bytes se perdieron\n");
  printf("  - Donde se hizo el malloc (archivo y linea)\n");

  // Demostración correcta
  printf("\n=== Version correcta ===\n");
  funcion_sin_leak();
  printf("funcion_sin_leak() reserva y libera correctamente.\n");

  return 0;
}
