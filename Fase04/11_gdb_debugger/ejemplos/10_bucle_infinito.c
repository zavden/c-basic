#include <stdio.h>

// BUG INTENCIONAL: bucle infinito.
// El programa se cuelga. Usa GDB para interrumpirlo y diagnosticar.
//
// Sesión sugerida:
//   (gdb) run
//   (el programa se cuelga, no imprime nada más)
//   Ctrl+C                ← interrumpir
//   (gdb) bt              ← ver dónde está
//   (gdb) print i
//   (gdb) print n
//   → Descubrir por qué la condición nunca se cumple

void buscar_valor(int *arr, int n, int objetivo) {
  int i = 0;
  while (arr[i] != objetivo) {  // BUG: no verifica i < n
    i++;                         // Si objetivo no está en arr, bucle infinito
    // (y eventualmente segfault al salir del array)
  }
  printf("Encontrado en indice %d\n", i);
}

void cuenta_regresiva(int desde) {
  unsigned int i = (unsigned int)desde;
  while (i >= 0) {  // BUG: unsigned siempre >= 0, nunca termina
    printf("%u...\n", i);
    i--;
    // Cuando i es 0 y hace i--, se convierte en 4294967295
  }
  printf("Boom!\n");
}

int main() {
  printf("=== Bucle infinito ===\n\n");

  int datos[] = {5, 12, 8, 3, 19, 7};
  int n = 6;

  printf("Buscando 8: ");
  buscar_valor(datos, n, 8);  // Funciona: 8 está en el array

  printf("Buscando 99: ");
  buscar_valor(datos, n, 99);  // BUG: 99 no está → bucle infinito

  // Esta línea nunca se alcanza
  printf("Cuenta regresiva:\n");
  cuenta_regresiva(5);

  return 0;
}

// CORRECCIONES:
// 1. buscar_valor: while (i < n && arr[i] != objetivo)
//    Si no se encontró: if (i >= n) printf("No encontrado\n");
// 2. cuenta_regresiva: usar int (con signo) en vez de unsigned int
//    O cambiar condición: while (i > 0) y manejar el 0 aparte
