#include <stdio.h>

// BUG LÓGICO: no crashea pero da resultado incorrecto.
// Usa GDB para encontrar dónde el cálculo diverge de lo esperado.
//
// Sesión sugerida:
//   (gdb) break calcular_promedio
//   (gdb) run
//   (gdb) step           ← entrar en la función
//   (gdb) display suma
//   (gdb) display i
//   (gdb) next            ← avanzar por el bucle
//   → Observar que suma usa tipo int, perdiendo precisión

float calcular_promedio(int *notas, int n) {
  int suma = 0;  // BUG: debería ser float o hacer cast al dividir
  for (int i = 0; i < n; i++) {
    suma += notas[i];
  }
  return suma / n;  // BUG: división entera, trunca decimales
}

int encontrar_maximo(int *arr, int n) {
  int max = arr[0];
  for (int i = 0; i < n; i++) {  // BUG: debería empezar en i=1
    if (arr[i] > max) {          // (no es grave, pero es ineficiente)
      max = arr[i];
    }
  }
  return max;
}

int contar_aprobados(int *notas, int n, int minimo) {
  int count = 0;
  for (int i = 0; i < n; i++) {
    if (notas[i] > minimo) {  // BUG: debería ser >= (aprobado = mínimo incluido)
      count++;
    }
  }
  return count;
}

int main() {
  printf("=== Bug logico: resultado incorrecto ===\n\n");

  int notas[] = {7, 8, 6, 9, 10, 5, 8, 7};
  int n = sizeof(notas) / sizeof(notas[0]);

  float promedio = calcular_promedio(notas, n);
  int maximo = encontrar_maximo(notas, n);
  int aprobados = contar_aprobados(notas, n, 6);

  printf("Notas: ");
  for (int i = 0; i < n; i++) printf("%d ", notas[i]);
  printf("\n\n");

  printf("Promedio: %.2f\n", promedio);
  printf("  Esperado: 7.50, Obtenido: %.2f %s\n",
         promedio, promedio == 7.50f ? "OK" : "*** ERROR ***");

  printf("Maximo: %d\n", maximo);
  printf("  Esperado: 10, Obtenido: %d %s\n",
         maximo, maximo == 10 ? "OK" : "*** ERROR ***");

  printf("Aprobados (>=6): %d\n", aprobados);
  printf("  Esperado: 7, Obtenido: %d %s\n",
         aprobados, aprobados == 7 ? "OK" : "*** ERROR ***");

  return 0;
}

// CORRECCIONES:
// 1. calcular_promedio: return (float)suma / n;
// 2. contar_aprobados: if (notas[i] >= minimo) en vez de >
