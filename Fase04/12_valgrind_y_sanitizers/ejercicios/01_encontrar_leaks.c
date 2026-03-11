// RETO 01: Encontrar y corregir memory leaks con Valgrind
//
// Este programa tiene 3 MEMORY LEAKS. Tu tarea:
// 1. Compilar: gcc -g -O0 -Wall -Wextra -std=c11 01_encontrar_leaks.c -o 01
// 2. Ejecutar: valgrind --leak-check=full ./01
// 3. Leer el reporte de Valgrind e identificar los 3 leaks
// 4. Corregir los leaks (agregar los free necesarios)
// 5. Re-ejecutar con Valgrind y verificar: "no leaks are possible"
//
// PISTAS:
// - Valgrind te dice DÓNDE se hizo el malloc del bloque perdido
// - Cada leak está en una función diferente
// - Busca los comentarios "LEAK" en el código

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// LEAK 1: en esta función
char *duplicar_string(const char *original) {
  char *copia = malloc(strlen(original) + 1);
  if (copia == NULL) return NULL;
  strcpy(copia, original);
  return copia;  // El llamante debe hacer free
}

// LEAK 2: en esta función
int *generar_secuencia(int n) {
  int *seq = malloc((size_t)n * sizeof(int));
  if (seq == NULL) return NULL;
  for (int i = 0; i < n; i++) {
    seq[i] = (i + 1) * (i + 1);
  }
  return seq;  // El llamante debe hacer free
}

// LEAK 3: en esta función (leak interno)
void procesar_datos(int n) {
  int *temporal = malloc((size_t)n * sizeof(int));
  if (temporal == NULL) return;

  for (int i = 0; i < n; i++) {
    temporal[i] = i * 2;
  }

  int suma = 0;
  for (int i = 0; i < n; i++) {
    suma += temporal[i];
  }
  printf("  Suma procesada: %d\n", suma);

  // LEAK 3: falta free(temporal)
}

int main() {
  printf("=== Encontrar leaks ===\n\n");

  // LEAK 1: duplicar_string retorna memoria malloc'd
  char *nombre = duplicar_string("WebGPU Renderer");
  printf("Nombre: %s\n", nombre);
  // Falta: free(nombre)

  // LEAK 2: generar_secuencia retorna memoria malloc'd
  int *cuadrados = generar_secuencia(5);
  if (cuadrados != NULL) {
    printf("Cuadrados: ");
    for (int i = 0; i < 5; i++) printf("%d ", cuadrados[i]);
    printf("\n");
    // Falta: free(cuadrados)
  }

  // LEAK 3: procesar_datos tiene leak interno
  procesar_datos(10);

  printf("\nEjecuta con: valgrind --leak-check=full ./01\n");
  return 0;
}

// TODO: Después de corregir, Valgrind debe decir:
// "All heap blocks were freed -- no leaks are possible"
// "ERROR SUMMARY: 0 errors from 0 contexts"
//
// Leak 1 corrección: ___
// Leak 2 corrección: ___
// Leak 3 corrección: ___
