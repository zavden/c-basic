#include <stdio.h>

int main() {
  // Los if se pueden anidar (meter uno dentro de otro).
  // Igual que en Python, pero con llaves.

  int edad = 25;
  int tiene_licencia = 1;
  int tiene_multas = 0;

  printf("Edad: %d, Licencia: %d, Multas: %d\n\n", edad, tiene_licencia,
         tiene_multas);

  if (edad >= 18) {
    printf("Es mayor de edad.\n");
    if (tiene_licencia) {
      printf("  Tiene licencia de conducir.\n");
      if (!tiene_multas) {
        printf("  Sin multas pendientes.\n");
        printf("  => Puede alquilar un auto.\n");
      } else {
        printf("  Tiene multas pendientes.\n");
        printf("  => NO puede alquilar.\n");
      }
    } else {
      printf("  No tiene licencia.\n");
      printf("  => NO puede alquilar.\n");
    }
  } else {
    printf("Es menor de edad. No puede alquilar.\n");
  }

  // Alternativa más limpia: combinar condiciones con &&
  printf("\n--- Mismo resultado con && ---\n");
  if (edad >= 18 && tiene_licencia && !tiene_multas) {
    printf("Puede alquilar un auto.\n");
  } else {
    printf("No puede alquilar.\n");
  }

  return 0;
}
