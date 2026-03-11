#include <stdio.h>

int main() {
  // Cada tipo de puntero sabe cuántos bytes leer al desreferenciar.
  // int*   -> lee 4 bytes
  // char*  -> lee 1 byte
  // double*-> lee 8 bytes

  int entero = 42;
  float decimal = 3.14f;
  double grande = 2.718281828;
  char letra = 'A';

  int    *ptr_int    = &entero;
  float  *ptr_float  = &decimal;
  double *ptr_double = &grande;
  char   *ptr_char   = &letra;

  printf("=== Valores via punteros ===\n");
  printf("*ptr_int    = %d\n", *ptr_int);
  printf("*ptr_float  = %.2f\n", *ptr_float);
  printf("*ptr_double = %.9f\n", *ptr_double);
  printf("*ptr_char   = '%c' (ASCII %d)\n", *ptr_char, *ptr_char);

  // Todos los punteros tienen el MISMO tamaño (8 bytes en 64-bit)
  printf("\n=== Tamaño de los punteros (todos iguales) ===\n");
  printf("sizeof(int*)    = %zu bytes\n", sizeof(int *));
  printf("sizeof(float*)  = %zu bytes\n", sizeof(float *));
  printf("sizeof(double*) = %zu bytes\n", sizeof(double *));
  printf("sizeof(char*)   = %zu bytes\n", sizeof(char *));

  // Pero el DATO al que apuntan tiene tamaño diferente:
  printf("\n=== Tamaño de los datos apuntados ===\n");
  printf("sizeof(*ptr_int)    = %zu bytes\n", sizeof(*ptr_int));
  printf("sizeof(*ptr_float)  = %zu bytes\n", sizeof(*ptr_float));
  printf("sizeof(*ptr_double) = %zu bytes\n", sizeof(*ptr_double));
  printf("sizeof(*ptr_char)   = %zu bytes\n", sizeof(*ptr_char));

  // Esto es por lo que NO debes mezclar tipos:
  // Si usas un int* para apuntar a un float, al desreferenciar
  // leerá 4 bytes como si fuera entero, no como flotante,
  // obteniendo basura.

  return 0;
}
