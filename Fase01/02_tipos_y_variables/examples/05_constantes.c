#include <stdio.h>

// #define crea una constante SIN TIPO: el preprocesador hace copiar-pegar.
// Es como un "buscar y reemplazar" antes de compilar.
#define PI_MACRO 3.14159
#define MAX_JUGADORES 4

int main() {
  // const crea una constante CON TIPO: el compilador sabe qué es y la protege.
  const double pi = 3.14159265358979;
  const int max_vidas = 3;

  printf("=== Constantes con #define (sin tipo) ===\n");
  printf("PI_MACRO = %f\n", PI_MACRO);
  printf("MAX_JUGADORES = %d\n", MAX_JUGADORES);

  printf("\n=== Constantes con const (con tipo) ===\n");
  printf("pi = %.15f\n", pi);
  printf("max_vidas = %d\n", max_vidas);

  // Si intentas: pi = 2.0; -> el compilador te dará un ERROR.
  // Si intentas: PI_MACRO = 2.0; -> error de sintaxis (no es una variable).

  // ¿Cuál usar?
  // - #define: para constantes simples, flags, configuración del preprocesador
  // - const: para todo lo demás (tiene tipo, el compilador puede verificar)

  double radio = 5.0;
  double area = pi * radio * radio;
  printf("\nÁrea del círculo con radio %.1f: %.2f\n", radio, area);

  return 0;
}
