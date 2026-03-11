#include <stdio.h>

int main() {
  // TRAMPA: Si olvidas el break, la ejecución "cae" (fallthrough)
  // al siguiente case sin verificar la condición.

  printf("=== Sin break (fallthrough accidental) ===\n");
  int x = 1;
  printf("x = %d, se imprime:\n", x);

  switch (x) {
    case 1:
      printf("  Uno\n");
      // ¡Sin break! Cae al case 2...
    case 2:
      printf("  Dos\n");
      // ¡Sin break! Cae al case 3...
    case 3:
      printf("  Tres\n");
      break; // Aquí sí para
  }
  // Resultado: imprime Uno, Dos Y Tres (¡los tres!)

  printf("\n=== Con break (comportamiento correcto) ===\n");
  printf("x = %d, se imprime:\n", x);

  switch (x) {
    case 1:
      printf("  Uno\n");
      break;
    case 2:
      printf("  Dos\n");
      break;
    case 3:
      printf("  Tres\n");
      break;
  }
  // Resultado: solo imprime Uno

  // Fallthrough INTENCIONAL: agrupar cases que comparten código
  printf("\n=== Fallthrough intencional (agrupar) ===\n");
  char tecla = 's';
  printf("Tecla '%c': ", tecla);

  switch (tecla) {
    case 's':
    case 'S':
      // fallthrough intencional: 's' y 'S' hacen lo mismo
      printf("Guardar archivo\n");
      break;
    case 'q':
    case 'Q':
      printf("Salir del programa\n");
      break;
    default:
      printf("Tecla no reconocida\n");
      break;
  }

  return 0;
}
