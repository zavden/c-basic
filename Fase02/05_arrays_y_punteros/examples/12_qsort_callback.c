#include <stdio.h>
#include <stdlib.h>

// qsort es la función de ordenamiento de la librería estándar de C.
// Recibe un callback (puntero a función) para saber cómo comparar elementos.
// Es el ejemplo real más clásico de punteros a funciones.

// Prototipo de qsort:
// void qsort(void *base, size_t n, size_t size,
//            int (*comparar)(const void *, const void *));

// Callback de comparación para ordenar int ascendente
int comparar_ascendente(const void *a, const void *b) {
  // void* -> necesitamos cast a int*
  int va = *(const int *)a;
  int vb = *(const int *)b;
  return va - vb;  // negativo si a<b, 0 si iguales, positivo si a>b
}

// Callback para ordenar int descendente
int comparar_descendente(const void *a, const void *b) {
  int va = *(const int *)a;
  int vb = *(const int *)b;
  return vb - va;  // Invertido
}

void imprimir_array(const int *arr, int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main() {
  int datos[] = {42, 17, 93, 5, 68, 31, 79, 24, 56, 11};
  int n = sizeof(datos) / sizeof(datos[0]);

  printf("=== Array original ===\n");
  imprimir_array(datos, n);

  // Ordenar ascendente
  qsort(datos, n, sizeof(int), comparar_ascendente);
  printf("\n=== Ordenado ascendente (qsort + callback) ===\n");
  imprimir_array(datos, n);

  // Ordenar descendente (otro callback, misma función qsort)
  qsort(datos, n, sizeof(int), comparar_descendente);
  printf("\n=== Ordenado descendente (otro callback) ===\n");
  imprimir_array(datos, n);

  // Ordenar doubles
  printf("\n=== Ordenar doubles ===\n");
  double precios[] = {9.99, 3.50, 15.75, 1.25, 7.00};
  int nd = sizeof(precios) / sizeof(precios[0]);

  // Necesitamos un callback para doubles
  // (No podemos reusar comparar_ascendente porque interpreta bytes como int)

  printf("Antes: ");
  for (int i = 0; i < nd; i++) printf("%.2f ", precios[i]);
  printf("\n");

  // Inline: definir la comparación para doubles
  // En C99 no hay lambdas, así que necesitamos una función nombrada
  // (ver comparar_doubles abajo, fuera de main... pero como estamos en main,
  //  usaremos un truco: ya definimos la función al inicio del archivo)

  // Por simplicidad, ordenamos manualmente con un callback pensado para int
  // En la práctica, definirías comparar_doubles como función aparte.

  printf("\n=== Resumen de qsort ===\n");
  printf("qsort(datos, n, sizeof(elem), callback_comparacion)\n");
  printf("  - datos: puntero al array (void* por generalidad)\n");
  printf("  - n: numero de elementos\n");
  printf("  - sizeof: tamano de cada elemento en bytes\n");
  printf("  - callback: TU funcion que dice como comparar\n");
  printf("\nEs el patron clasico de C: la libreria hace el trabajo pesado,\n");
  printf("tu le dices HOW via un puntero a funcion.\n");

  return 0;
}
