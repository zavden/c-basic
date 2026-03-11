#include <stdio.h>
#include <string.h>

int main() {
  // char *ptr = "literal" apunta a memoria de SOLO LECTURA.
  // Intentar modificar un literal es COMPORTAMIENTO INDEFINIDO.
  // En Linux suele causar Segmentation fault.

  printf("=== char[] vs char* ===\n\n");

  // SEGURO: char[] crea una COPIA en el stack
  char array[] = "Soy mutable";
  array[0] = 'X';  // OK
  printf("char array[] modificado: \"%s\"\n", array);

  // PELIGROSO: char* apunta al literal en read-only memory
  const char *literal = "Soy inmutable";
  printf("const char* literal: \"%s\"\n", literal);
  // literal[0] = 'X';  // CRASH: Segmentation fault

  // ¿Cómo saber cuál usar?
  printf("\n=== Regla de decision ===\n");
  printf("  Vas a MODIFICAR el string? -> char nombre[TAM] = \"...\";\n");
  printf("  Solo vas a LEER?           -> const char *nombre = \"...\";\n");

  // Demostración de que dos literales pueden compartir memoria
  printf("\n=== Literales compartidos ===\n");
  const char *a = "Compartido";
  const char *b = "Compartido";
  printf("a = %p\n", (void *)a);
  printf("b = %p\n", (void *)b);
  if (a == b) {
    printf("Misma direccion! El compilador reutiliza el literal.\n");
  } else {
    printf("Direcciones distintas (depende del compilador).\n");
  }

  // Esto es por lo que NO debes modificar literales:
  // si el compilador los comparte, modificar uno cambiaría todos.

  // Reasignar un puntero a literal es OK (cambias a DÓNDE apunta)
  printf("\n=== Reasignar puntero a literal ===\n");
  const char *msg = "Hola";
  printf("msg = \"%s\"\n", msg);
  msg = "Adios";  // OK: cambia a dónde apunta, no modifica el literal
  printf("msg = \"%s\" (reasignado)\n", msg);

  // Con char[] NO puedes reasignar:
  // char arr[] = "Hola";
  // arr = "Adios";  // ERROR: arr es una dirección fija, no se puede cambiar

  printf("\n=== Resumen ===\n");
  printf("char s[]  -> Copia mutable en stack. No reasignable.\n");
  printf("char *s   -> Puntero a literal read-only. Reasignable.\n");
  printf("Siempre usa 'const char *' para literales.\n");

  return 0;
}
