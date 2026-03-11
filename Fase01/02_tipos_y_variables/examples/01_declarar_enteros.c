#include <stdio.h>

int main() {
  // En C, SIEMPRE declaras el tipo antes del nombre de la variable.
  // En Python: edad = 25 (Python adivina que es int)
  // En C:     int edad = 25; (tú le dices que es int)

  int edad = 25;
  int temperatura = -10;
  unsigned int poblacion = 3000000;
  long distancia_km = 384400; // Distancia Tierra-Luna

  printf("Edad: %d\n", edad);
  printf("Temperatura: %d grados\n", temperatura);
  printf("Poblacion: %u habitantes\n", poblacion);
  printf("Distancia Tierra-Luna: %ld km\n", distancia_km);

  return 0;
}
