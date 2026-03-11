#include <stdio.h>

// PASO POR VALOR: C copia el valor del argumento al parámetro.
// Modificar el parámetro dentro de la función NO afecta la variable original.
// Esto es la gran diferencia con Python (donde listas/dicts se pasan "por referencia").

void intentar_duplicar(int x) {
  printf("  Dentro de la funcion: x = %d\n", x);
  x = x * 2;
  printf("  Despues de x * 2:    x = %d\n", x);
  // Pero 'x' aquí es una COPIA. El original no se toca.
}

void mostrar_rango(int inicio, int fin) {
  printf("  Rango [%d, %d]: ", inicio, fin);
  for (int i = inicio; i <= fin; i++) {
    printf("%d ", i);
  }
  printf("\n");
}

int maximo(int a, int b) {
  if (a > b) {
    return a;
  }
  return b;
}

int main() {
  printf("=== Paso por valor (la copia) ===\n");
  int numero = 10;
  printf("Antes de llamar: numero = %d\n", numero);
  intentar_duplicar(numero);
  printf("Despues de llamar: numero = %d (NO cambio!)\n\n", numero);

  printf("=== Multiples parametros ===\n");
  mostrar_rango(1, 5);
  mostrar_rango(10, 15);

  printf("\n=== Retorno en condicional ===\n");
  printf("maximo(10, 25) = %d\n", maximo(10, 25));
  printf("maximo(99, 3)  = %d\n", maximo(99, 3));

  return 0;
}
