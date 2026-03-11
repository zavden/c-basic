#include <stdio.h>

// Cuando pasas un array a una función, en realidad estás pasando
// un PUNTERO al primer elemento. El array "decae" (decay) a puntero.

void imprimir_array(int *arr, int tamano) {
  // arr aquí es int*, no un array real.
  // sizeof(arr) sería 8 (tamaño del puntero), no el array completo.
  printf("  sizeof(arr) dentro de funcion = %zu (es un puntero!)\n",
         sizeof(arr));

  for (int i = 0; i < tamano; i++) {
    printf("  arr[%d] = %d\n", i, arr[i]);
  }
}

int main() {
  int numeros[] = {10, 20, 30, 40, 50};
  int tamano = sizeof(numeros) / sizeof(numeros[0]);  // 5

  printf("=== Array decae a puntero ===\n");
  printf("numeros         = %p (nombre del array = direccion del primer elem)\n",
         (void *)numeros);
  printf("&numeros[0]     = %p (direccion del primer elemento)\n",
         (void *)&numeros[0]);

  // Son la misma dirección
  if (numeros == &numeros[0]) {
    printf("numeros == &numeros[0] -> SI, son iguales.\n");
  }

  printf("\nsizeof(numeros) en main = %zu bytes (array completo: 5 ints)\n",
         sizeof(numeros));

  printf("\n=== arr[i] equivale a *(arr + i) ===\n");
  for (int i = 0; i < tamano; i++) {
    printf("  numeros[%d] = %d,  *(numeros + %d) = %d\n", i, numeros[i], i,
           *(numeros + i));
  }

  // Incluso funciona al revés (curiosidad sintáctica):
  // i[numeros] es lo mismo que numeros[i] porque a[b] = *(a+b) = *(b+a) = b[a]
  printf("\n=== Curiosidad: i[arr] == arr[i] ===\n");
  printf("  2[numeros] = %d (equivale a numeros[2])\n", 2 [numeros]);

  printf("\n=== Pasar array a funcion ===\n");
  imprimir_array(numeros, tamano);

  return 0;
}
