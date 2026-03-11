#include <stdio.h>

// BUG INTENCIONAL: dereferencia de puntero NULL.
// Este programa CRASHEA. Usa GDB para encontrar la línea exacta.
//
// Sesión sugerida:
//   (gdb) run
//   Program received signal SIGSEGV...
//   (gdb) bt
//   (gdb) frame 0
//   (gdb) print ptr
//   (gdb) print datos
//   → Verás que 'datos' es NULL (0x0)

void procesar(int *datos, int n) {
  int suma = 0;
  for (int i = 0; i < n; i++) {
    suma += datos[i];  // CRASH aquí si datos es NULL
  }
  printf("Suma = %d\n", suma);
}

int *obtener_datos(int exito) {
  if (exito) {
    static int arr[] = {1, 2, 3, 4, 5};
    return arr;
  }
  return NULL;  // Simula un error: no hay datos
}

int main() {
  printf("=== Segfault por NULL ===\n\n");

  // Caso 1: funciona
  int *datos1 = obtener_datos(1);
  procesar(datos1, 5);

  // Caso 2: CRASH — obtener_datos retorna NULL
  int *datos2 = obtener_datos(0);
  // Falta verificar NULL antes de usar
  procesar(datos2, 5);  // ← SEGFAULT

  return 0;
}

// CORRECCIÓN: agregar verificación antes de llamar a procesar:
//   if (datos2 != NULL) {
//       procesar(datos2, 5);
//   } else {
//       fprintf(stderr, "Error: no hay datos\n");
//   }
