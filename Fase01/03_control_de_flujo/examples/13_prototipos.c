#include <stdio.h>

// PROTOTIPOS (declaraciones adelantadas):
// Le dicen al compilador "estas funciones existen, confía en mí".
// Esto permite que main() las use ANTES de que aparezca su código.
int factorial(int n);
void imprimir_triangulo(int filas);

int main() {
  // Podemos llamar a las funciones porque declaramos sus prototipos arriba.
  // Sin los prototipos, GCC daría error porque lee de arriba a abajo.

  printf("=== Factorial ===\n");
  for (int i = 0; i <= 10; i++) {
    printf("%2d! = %d\n", i, factorial(i));
  }

  printf("\n=== Triangulo de asteriscos ===\n");
  imprimir_triangulo(5);

  return 0;
}

// DEFINICIONES (el código real de las funciones):
// Aparecen DESPUÉS de main, pero el compilador ya conoce sus firmas
// gracias a los prototipos de arriba.

int factorial(int n) {
  int resultado = 1;
  for (int i = 2; i <= n; i++) {
    resultado *= i;
  }
  return resultado;
}

void imprimir_triangulo(int filas) {
  for (int fila = 1; fila <= filas; fila++) {
    for (int col = 0; col < fila; col++) {
      printf("* ");
    }
    printf("\n");
  }
}
