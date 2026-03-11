#include <stdio.h>

int main() {
  // do-while: ejecuta el cuerpo PRIMERO, verifica la condición DESPUÉS.
  // Garantiza que el cuerpo se ejecute AL MENOS UNA VEZ.
  // No existe en Python (se simula con while True + break).

  // Ejemplo: mostrar un menú al menos una vez
  printf("=== Simulacion de menu con do-while ===\n");

  int opcion = 0;
  int intentos = 0;

  // Simulamos que el usuario elige opciones (sin scanf para este ejemplo)
  // En un programa real, usarías scanf dentro del do-while.
  do {
    intentos++;
    printf("\n--- Menu (intento %d) ---\n", intentos);
    printf("1) Jugar\n");
    printf("2) Opciones\n");
    printf("3) Salir\n");

    // Simulamos: en el intento 3 el usuario elige salir
    if (intentos == 1) {
      opcion = 1;
      printf("(Simulado) Eligio: Jugar\n");
    } else if (intentos == 2) {
      opcion = 2;
      printf("(Simulado) Eligio: Opciones\n");
    } else {
      opcion = 3;
      printf("(Simulado) Eligio: Salir\n");
    }
  } while (opcion != 3);  // OJO: lleva punto y coma al final

  printf("\nSalio del menu tras %d intentos.\n", intentos);

  // Diferencia clave vs while:
  printf("\n=== while vs do-while con condicion falsa ===\n");

  printf("while (0): ");
  while (0) {
    printf("Esto NUNCA se imprime.\n");
  }
  printf("(no se ejecuto)\n");

  printf("do-while (0): ");
  do {
    printf("Esto SI se imprime UNA vez.");
  } while (0);
  printf("\n");

  return 0;
}
