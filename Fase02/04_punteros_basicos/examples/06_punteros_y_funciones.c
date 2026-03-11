#include <stdio.h>

// SIN punteros: paso por valor (la función trabaja con una COPIA)
void duplicar_valor(int x) {
  x = x * 2;
  printf("  Dentro (valor): x = %d\n", x);
}

// CON punteros: paso por referencia (la función accede al ORIGINAL)
void duplicar_referencia(int *ptr) {
  *ptr = *ptr * 2;
  printf("  Dentro (referencia): *ptr = %d\n", *ptr);
}

// Función que "devuelve" múltiples resultados via punteros
void dividir(int a, int b, int *cociente, int *resto) {
  *cociente = a / b;
  *resto = a % b;
}

// Función que modifica un booleano de estado
void verificar_edad(int edad, int *es_mayor) {
  *es_mayor = (edad >= 18);
}

int main() {
  printf("=== Paso por VALOR (no modifica) ===\n");
  int n = 10;
  printf("Antes: n = %d\n", n);
  duplicar_valor(n);
  printf("Despues: n = %d (no cambio)\n\n", n);

  printf("=== Paso por REFERENCIA (sí modifica) ===\n");
  n = 10;
  printf("Antes: n = %d\n", n);
  duplicar_referencia(&n);
  printf("Despues: n = %d (cambio!)\n\n", n);

  printf("=== Multiples resultados via punteros ===\n");
  int q, r;
  dividir(17, 5, &q, &r);
  printf("17 / 5 = %d con resto %d\n\n", q, r);

  printf("=== Modificar estado via puntero ===\n");
  int mayor;
  verificar_edad(25, &mayor);
  printf("Edad 25: es_mayor = %d (%s)\n", mayor, mayor ? "Si" : "No");
  verificar_edad(15, &mayor);
  printf("Edad 15: es_mayor = %d (%s)\n", mayor, mayor ? "Si" : "No");

  return 0;
}
