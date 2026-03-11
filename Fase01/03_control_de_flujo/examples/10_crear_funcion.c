#include <stdio.h>

// En C, los tipos de TODOS los parámetros y del retorno son obligatorios.
// En Python: def saludar():    print("Hola")
// En C:     void saludar(void) { printf("Hola\n"); }

// Función sin parámetros y sin retorno
void saludar(void) {
  printf("Hola desde una funcion!\n");
}

// Función con parámetro y sin retorno
void imprimir_linea(int longitud) {
  for (int i = 0; i < longitud; i++) {
    printf("-");
  }
  printf("\n");
}

// Función con parámetros y con retorno
int sumar(int a, int b) {
  return a + b;
}

// Función que retorna double
double promedio(double a, double b) {
  return (a + b) / 2.0;
}

int main() {
  saludar();

  imprimir_linea(30);
  printf("Contenido importante\n");
  imprimir_linea(30);

  int resultado = sumar(15, 27);
  printf("\n15 + 27 = %d\n", resultado);

  // También puedes usar la función directamente en printf
  printf("3 + 4 = %d\n", sumar(3, 4));

  double prom = promedio(8.5, 9.3);
  printf("\nPromedio de 8.5 y 9.3 = %.2f\n", prom);

  return 0;
}
