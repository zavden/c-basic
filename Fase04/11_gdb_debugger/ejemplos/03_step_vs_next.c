#include <stdio.h>

// Practicar step vs next.
// Sesión sugerida:
//   (gdb) break main
//   (gdb) run
//   (gdb) next           ← ejecuta calcular_area sin entrar
//   vs
//   (gdb) step           ← ENTRA en calcular_area
//   (gdb) print base
//   (gdb) print altura
//   (gdb) finish          ← sale de la función y vuelve a main

float calcular_area(float base, float altura) {
  float area = base * altura / 2.0f;
  return area;
}

float calcular_perimetro(float a, float b, float c) {
  float suma = a + b + c;
  return suma;
}

void imprimir_resultado(const char *nombre, float valor) {
  printf("  %s = %.2f\n", nombre, valor);
}

int main() {
  printf("=== Step vs Next ===\n\n");

  float base = 10.0f;
  float altura = 5.0f;

  // step aquí → entra en calcular_area
  // next aquí → ejecuta calcular_area completa y pasa a la siguiente línea
  float area = calcular_area(base, altura);
  imprimir_resultado("Area", area);

  // Funciones anidadas
  float lado_a = 3.0f, lado_b = 4.0f, lado_c = 5.0f;
  float perimetro = calcular_perimetro(lado_a, lado_b, lado_c);
  imprimir_resultado("Perimetro", perimetro);

  // finish: si estás dentro de una función y quieres salir
  float area2 = calcular_area(7.0f, 3.0f);
  imprimir_resultado("Area 2", area2);

  printf("\nTotal figuras calculadas: 3\n");

  return 0;
}
