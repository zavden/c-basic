// RETO 03: Encontrar undefined behavior con UBSan
//
// Este programa "funciona" pero contiene UNDEFINED BEHAVIOR.
// Tu tarea:
// 1. Compilar CON UBSan:
//    gcc -g -O0 -fsanitize=undefined -std=c11 03_ubsan_bugs.c -o 03
//    ./03
// 2. Leer los reportes de UBSan
// 3. Corregir los 4 casos de undefined behavior
// 4. Re-ejecutar y verificar: sin reportes de UBSan
//
// PISTAS:
// - El programa parece funcionar sin UBSan, pero el comportamiento
//   es INDEFINIDO y podría fallar en otra máquina o con otro compilador.

#include <stdio.h>
#include <limits.h>

// BUG 1: overflow de entero con signo
int sumar_seguro(int a, int b) {
  return a + b;  // UB si a + b > INT_MAX
}

// BUG 2: división por cero potencial
int dividir(int a, int b) {
  return a / b;  // UB si b == 0
}

// BUG 3: shift fuera de rango
int crear_mascara(int bit) {
  return 1 << bit;  // UB si bit >= 32 o bit < 0
}

// BUG 4: acceso a array fuera de límites
int obtener_elemento(int *arr, int n, int idx) {
  return arr[idx];  // UB si idx < 0 o idx >= n
  (void)n;  // Suprimir warning de parámetro no usado
}

int main() {
  printf("=== UBSan: encontrar undefined behavior ===\n\n");

  // BUG 1: integer overflow
  printf("--- Integer overflow ---\n");
  int resultado = sumar_seguro(INT_MAX, 1);
  printf("INT_MAX + 1 = %d (UB!)\n", resultado);

  // BUG 2: posible división por cero
  printf("\n--- Division ---\n");
  int valores[] = {10, 5, 0, 3};
  for (int i = 0; i < 4; i++) {
    if (i == 2) {
      printf("  100 / %d = EVITADO (seria UB)\n", valores[i]);
      continue;  // Evitamos este caso aquí, pero la función no verifica
    }
    printf("  100 / %d = %d\n", valores[i], dividir(100, valores[i]));
  }

  // BUG 3: shift fuera de rango
  printf("\n--- Shifts ---\n");
  int bits[] = {0, 4, 8, 31, 32, -1};
  int n_bits = 6;
  for (int i = 0; i < n_bits; i++) {
    if (bits[i] >= 0 && bits[i] < 32) {
      printf("  1 << %d = %d\n", bits[i], crear_mascara(bits[i]));
    } else {
      printf("  1 << %d = INVALIDO (seria UB)\n", bits[i]);
      // Pero si llamáramos crear_mascara(bits[i]), sería UB
    }
  }

  // BUG 4: acceso fuera de límites
  printf("\n--- Array access ---\n");
  int arr[] = {10, 20, 30, 40, 50};
  int n = 5;
  printf("  arr[2] = %d\n", obtener_elemento(arr, n, 2));  // OK
  printf("  arr[4] = %d\n", obtener_elemento(arr, n, 4));  // OK
  // printf("arr[5] = %d\n", obtener_elemento(arr, n, 5));  // UB!
  // printf("arr[-1] = %d\n", obtener_elemento(arr, n, -1)); // UB!

  printf("\nSin UBSan, este programa parece funcionar.\n");
  printf("Con UBSan, se detectan los problemas.\n");

  return 0;
}

// TODO: Correcciones:
// Bug 1 (overflow): ___
// Bug 2 (div by zero): ___
// Bug 3 (shift): ___
// Bug 4 (array): ___
