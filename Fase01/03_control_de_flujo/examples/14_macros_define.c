#include <stdio.h>

// Macros simples (constantes sin tipo)
#define PI 3.14159
#define MAX_INTENTOS 3
#define NOMBRE_PROGRAMA "MiApp v1.0"

// Macros con parámetros (parecen funciones, pero son copiar-pegar de texto)
// SIEMPRE pon paréntesis alrededor de cada parámetro y del resultado completo.
#define CUADRADO(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ES_PAR(n) ((n) % 2 == 0)

int main() {
  printf("=== Macros constantes ===\n");
  printf("Programa: %s\n", NOMBRE_PROGRAMA);
  printf("PI = %f\n", PI);
  printf("Max intentos: %d\n\n", MAX_INTENTOS);

  printf("=== Macros con parametros ===\n");
  printf("CUADRADO(5) = %d\n", CUADRADO(5));
  printf("MAX(10, 20) = %d\n", MAX(10, 20));
  printf("MIN(10, 20) = %d\n", MIN(10, 20));

  // La trampa de las macros sin paréntesis:
  // Si CUADRADO fuera definido como: #define CUADRADO(x) x * x
  // Entonces CUADRADO(2+3) sería 2+3*2+3 = 11, no 25
  printf("\nCUADRADO(2+3) = %d (debe ser 25, no 11)\n", CUADRADO(2 + 3));

  printf("\n=== Compilacion condicional ===\n");

// Puedes definir DEBUG desde la línea de comandos:
// gcc -DDEBUG 14_macros_define.c -o programa
#ifdef DEBUG
  printf("[DEBUG] Modo depuracion activado.\n");
  printf("[DEBUG] Este mensaje solo aparece si compilas con -DDEBUG\n");
#else
  printf("Modo produccion (compila con -DDEBUG para ver mensajes extra).\n");
#endif

  printf("\n=== Macro como booleano ===\n");
  for (int i = 1; i <= 10; i++) {
    printf("%d es %s\n", i, ES_PAR(i) ? "par" : "impar");
  }

  return 0;
}
