#include <stdio.h>

// Practicar breakpoints condicionales.
// Sesión sugerida:
//   (gdb) break 28 if i == 50
//   (gdb) run
//   (gdb) print i           ← debería ser 50
//   (gdb) print suma
//   (gdb) print arr[i]
//
//   (gdb) delete 1
//   (gdb) break 28 if arr[i] > 900
//   (gdb) run
//   (gdb) print i            ← primer i donde arr[i] > 900

#define N 100

int main() {
  printf("=== Breakpoints condicionales ===\n\n");

  int arr[N];
  for (int i = 0; i < N; i++) {
    arr[i] = i * i;  // 0, 1, 4, 9, 16, 25, ...
  }

  // Calcular suma
  long suma = 0;
  for (int i = 0; i < N; i++) {
    suma += arr[i];
    // break aquí con condiciones:
    //   if i == 50     → ver el estado a mitad del cálculo
    //   if suma > 10000 → ver cuándo la suma supera 10000
    //   if arr[i] > 900 → primer cuadrado mayor a 900
  }

  printf("Suma de cuadrados 0..99 = %ld\n", suma);

  // Buscar un valor específico
  int objetivo = 2025;  // 45^2
  int encontrado = -1;
  for (int i = 0; i < N; i++) {
    if (arr[i] == objetivo) {
      encontrado = i;
      break;
    }
  }

  if (encontrado >= 0) {
    printf("arr[%d] = %d (encontrado)\n", encontrado, objetivo);
  } else {
    printf("%d no encontrado\n", objetivo);
  }

  // Múltiples condiciones interesantes
  printf("\nValores interesantes:\n");
  for (int i = 0; i < N; i++) {
    if (arr[i] % 100 == 0 && arr[i] > 0) {
      printf("  arr[%d] = %d (multiplo de 100)\n", i, arr[i]);
    }
  }

  return 0;
}
