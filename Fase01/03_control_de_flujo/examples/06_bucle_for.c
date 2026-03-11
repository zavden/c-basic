#include <stdio.h>

int main() {
  // Python: for i in range(5):     print(i)
  // C:     for (int i = 0; i < 5; i++) { printf("%d\n", i); }
  //
  // Las 3 partes: (inicialización; condición; actualización)

  printf("=== Contar de 0 a 4 ===\n");
  for (int i = 0; i < 5; i++) {
    printf("i = %d\n", i);
  }

  printf("\n=== Contar de 1 a 10 ===\n");
  for (int i = 1; i <= 10; i++) {
    printf("%d ", i);
  }
  printf("\n");

  printf("\n=== Contar de 10 a 0 (hacia atras) ===\n");
  for (int i = 10; i >= 0; i--) {
    printf("%d ", i);
  }
  printf("\n");

  printf("\n=== Saltar de 2 en 2 ===\n");
  for (int i = 0; i <= 20; i += 2) {
    printf("%d ", i);
  }
  printf("\n");

  // Tabla de multiplicar
  printf("\n=== Tabla del 7 ===\n");
  for (int i = 1; i <= 10; i++) {
    printf("7 x %2d = %2d\n", i, 7 * i);
  }

  return 0;
}
