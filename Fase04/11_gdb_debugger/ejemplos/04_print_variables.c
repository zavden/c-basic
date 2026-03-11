#include <stdio.h>

// Practicar print con distintos tipos de datos.
// Sesión sugerida:
//   (gdb) break 30
//   (gdb) run
//   (gdb) print entero
//   (gdb) print/x entero       ← hexadecimal
//   (gdb) print/t entero       ← binario
//   (gdb) print decimal
//   (gdb) print caracter
//   (gdb) print/d caracter     ← valor numérico del char
//   (gdb) print texto
//   (gdb) print/s texto        ← como string
//   (gdb) info locals          ← todas las variables locales

int main() {
  // Enteros
  int entero = 42;
  int negativo = -17;
  unsigned int sin_signo = 255;

  // Flotantes
  float decimal = 3.14159f;
  double preciso = 2.718281828459045;

  // Caracteres
  char caracter = 'A';
  char texto[] = "Hola GDB";

  // Poner breakpoint aquí y explorar con print
  printf("=== Inspeccionar variables ===\n\n");

  printf("entero = %d (hex: 0x%X, bin: ver con print/t)\n", entero, entero);
  printf("negativo = %d\n", negativo);
  printf("sin_signo = %u\n", sin_signo);
  printf("decimal = %f\n", decimal);
  printf("preciso = %.15f\n", preciso);
  printf("caracter = '%c' (ASCII %d)\n", caracter, caracter);
  printf("texto = \"%s\"\n", texto);

  // Modificar y observar
  entero = 100;
  decimal = 9.81f;
  caracter = 'Z';

  printf("\nDespues de modificar:\n");
  printf("entero = %d\n", entero);
  printf("decimal = %f\n", decimal);
  printf("caracter = '%c'\n", caracter);

  // sizeof de cada tipo
  printf("\nTamanos:\n");
  printf("  int:      %zu bytes\n", sizeof(int));
  printf("  float:    %zu bytes\n", sizeof(float));
  printf("  double:   %zu bytes\n", sizeof(double));
  printf("  char:     %zu bytes\n", sizeof(char));
  printf("  texto[]:  %zu bytes\n", sizeof(texto));

  return 0;
}
