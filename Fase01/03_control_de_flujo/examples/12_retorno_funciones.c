#include <stdio.h>

// Una función puede retornar CUALQUIER tipo: int, float, double, char...
// Solo puede retornar UN valor (a diferencia de Python que puede retornar tuplas).

int valor_absoluto(int x) {
  if (x < 0) {
    return -x;  // return sale de la función INMEDIATAMENTE
  }
  return x;     // Solo llega aquí si x >= 0
}

// Retornar un char
char calificacion(int nota) {
  if (nota >= 90) return 'A';
  if (nota >= 80) return 'B';
  if (nota >= 70) return 'C';
  if (nota >= 60) return 'D';
  return 'F';
}

// Retornar un "booleano" (int: 0 o 1)
int es_par(int n) {
  return (n % 2 == 0);  // La comparación ya devuelve 0 o 1
}

int es_positivo(int n) {
  return (n > 0);
}

// void: no retorna nada
void imprimir_resultado(int nota) {
  char letra = calificacion(nota);
  printf("Nota %d = %c", nota, letra);
  if (letra == 'F') {
    printf(" (Reprobado)");
  }
  printf("\n");
  // No hay return con valor (puedes poner 'return;' o nada)
}

int main() {
  printf("=== valor_absoluto ===\n");
  printf("|5|  = %d\n", valor_absoluto(5));
  printf("|-3| = %d\n", valor_absoluto(-3));
  printf("|0|  = %d\n", valor_absoluto(0));

  printf("\n=== calificacion (retorna char) ===\n");
  imprimir_resultado(95);
  imprimir_resultado(73);
  imprimir_resultado(55);

  printf("\n=== funciones booleanas (retornan 0 o 1) ===\n");
  printf("es_par(4) = %d\n", es_par(4));
  printf("es_par(7) = %d\n", es_par(7));

  // Usar funciones booleanas directamente en if
  int num = 42;
  if (es_par(num) && es_positivo(num)) {
    printf("%d es par y positivo.\n", num);
  }

  return 0;
}
