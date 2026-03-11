#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ASSERTIONS: verificaciones de debug en desarrollo.
//
// Con assertions (desarrollo):
//   emcc 10_assertions.c -o build/10_debug.html -O0 -s ASSERTIONS=1
//
// Sin assertions (producción):
//   emcc 10_assertions.c -o build/10_prod.html -Os -s ASSERTIONS=0
//
// Las assertions de Emscripten verifican:
//   - Accesos a memoria fuera de rango
//   - Stack overflow
//   - malloc que retorna NULL
//   - Llamadas a funciones inexistentes
//
// Comparar tamaños:
//   ls -lh build/10_debug.js build/10_prod.js

// Programa que hace cosas que las assertions detectan
void usar_memoria_correctamente() {
  printf("--- Uso correcto de memoria ---\n");

  int *arr = malloc(10 * sizeof(int));
  if (arr == NULL) {
    printf("  malloc fallo\n");
    return;
  }

  for (int i = 0; i < 10; i++) {
    arr[i] = i * i;
  }

  printf("  Array: ");
  for (int i = 0; i < 10; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  free(arr);
  printf("  Memoria liberada correctamente.\n");
}

void demostrar_strings() {
  printf("\n--- Operaciones con strings ---\n");

  char buffer[50];
  const char *palabras[] = {"Hola", " ", "Wasm", " ", "Produccion"};
  buffer[0] = '\0';

  for (int i = 0; i < 5; i++) {
    if (strlen(buffer) + strlen(palabras[i]) < sizeof(buffer) - 1) {
      strcat(buffer, palabras[i]);
    }
  }

  printf("  Resultado: \"%s\"\n", buffer);
  printf("  Longitud: %zu / %zu\n", strlen(buffer), sizeof(buffer) - 1);
}

int main() {
  printf("=== ASSERTIONS: debug vs produccion ===\n\n");

#ifdef __EMSCRIPTEN__
  printf("Compilado con emcc.\n\n");
#endif

  usar_memoria_correctamente();
  demostrar_strings();

  printf("\n--- Resumen ---\n");
  printf("En desarrollo: -s ASSERTIONS=1 (detecta errores)\n");
  printf("En produccion: -s ASSERTIONS=0 (mas pequeno y rapido)\n");
  printf("Con -O2 o superior, ASSERTIONS=0 es el default.\n");

  return 0;
}
