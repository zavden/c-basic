#include <stdio.h>

int main() {
  // break: sale del bucle INMEDIATAMENTE.
  // continue: salta al INICIO de la siguiente iteración.
  // Funcionan igual que en Python.

  printf("=== break: salir del bucle ===\n");
  printf("Buscando el primer multiplo de 7 mayor que 50: ");
  for (int i = 51; i < 100; i++) {
    if (i % 7 == 0) {
      printf("%d\n", i);
      break;  // Encontrado, salir del bucle
    }
  }

  printf("\n=== continue: saltar una iteracion ===\n");
  printf("Numeros del 1 al 10, saltando los multiplos de 3:\n");
  for (int i = 1; i <= 10; i++) {
    if (i % 3 == 0) {
      continue;  // Salta el printf de abajo y va a i++
    }
    printf("%d ", i);
  }
  printf("\n");

  // Combinando break y continue
  printf("\n=== Combinando ambos ===\n");
  printf("Imprime pares, para al encontrar un multiplo de 10:\n");
  for (int i = 1; i < 50; i++) {
    if (i % 2 != 0) {
      continue;  // Saltar impares
    }
    if (i % 10 == 0) {
      printf("[stop en %d]\n", i);
      break;  // Parar en el primer múltiplo de 10
    }
    printf("%d ", i);
  }

  // break en while
  printf("\n\n=== break en while (bucle infinito controlado) ===\n");
  int contador = 0;
  while (1) {  // Bucle infinito
    contador++;
    if (contador > 5) {
      break;  // Salida manual
    }
    printf("Iteracion %d\n", contador);
  }
  printf("Salio del bucle infinito.\n");

  return 0;
}
