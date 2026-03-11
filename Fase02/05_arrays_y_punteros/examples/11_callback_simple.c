#include <stdio.h>

// Un "callback" es una función que le pasas a OTRA función para que
// la llame cuando lo necesite. Es el patrón fundamental de las APIs
// asíncronas (WebGPU, event listeners, etc.).

// Definimos un tipo para simplificar la sintaxis
typedef int (*Comparador)(int, int);

// Función que recibe otra función como parámetro (callback)
int aplicar_a_pares(const int *arr, int n, Comparador func) {
  if (n < 2) return 0;
  int resultado = func(arr[0], arr[1]);
  for (int i = 2; i < n; i++) {
    resultado = func(resultado, arr[i]);
  }
  return resultado;
}

// Funciones que podemos usar como callbacks
int maximo(int a, int b) {
  return (a > b) ? a : b;
}

int minimo(int a, int b) {
  return (a < b) ? a : b;
}

int acumular_suma(int a, int b) {
  return a + b;
}

// Callback con void: acción sobre cada elemento
typedef void (*Accion)(int, int);  // (indice, valor)

void para_cada(const int *arr, int n, Accion func) {
  for (int i = 0; i < n; i++) {
    func(i, arr[i]);
  }
}

void imprimir_elemento(int indice, int valor) {
  printf("  [%d] = %d\n", indice, valor);
}

void imprimir_cuadrado(int indice, int valor) {
  printf("  [%d] = %d^2 = %d\n", indice, valor, valor * valor);
}

int main() {
  int datos[] = {3, 7, 1, 9, 4, 6, 2, 8, 5};
  int n = sizeof(datos) / sizeof(datos[0]);

  printf("=== Callback: encontrar maximo ===\n");
  printf("  Maximo = %d\n", aplicar_a_pares(datos, n, maximo));

  printf("\n=== Callback: encontrar minimo ===\n");
  printf("  Minimo = %d\n", aplicar_a_pares(datos, n, minimo));

  printf("\n=== Callback: sumar todos ===\n");
  printf("  Suma = %d\n", aplicar_a_pares(datos, n, acumular_suma));

  printf("\n=== para_cada con imprimir_elemento ===\n");
  para_cada(datos, n, imprimir_elemento);

  printf("\n=== para_cada con imprimir_cuadrado ===\n");
  para_cada(datos, n, imprimir_cuadrado);

  // En WebGPU, los callbacks se usan para:
  // - Recibir notificaciones cuando un buffer está listo
  // - Manejar errores de la GPU
  // - Procesar resultados de operaciones asíncronas
  // El patrón es el mismo: pasas un puntero a tu función.

  return 0;
}
