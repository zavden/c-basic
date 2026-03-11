#include <stdio.h>

// void* es el puntero "comodín": puede apuntar a CUALQUIER tipo.
// Es el mecanismo de C para hacer funciones genéricas.
// malloc() devuelve void* y las APIs de WebGPU lo usan extensamente.

// Función genérica que imprime un valor de cualquier tipo
void imprimir_generico(void *dato, char tipo) {
  switch (tipo) {
    case 'i':
      printf("  int: %d\n", *(int *)dato);
      break;
    case 'f':
      printf("  float: %.2f\n", *(float *)dato);
      break;
    case 'd':
      printf("  double: %.4f\n", *(double *)dato);
      break;
    case 'c':
      printf("  char: '%c'\n", *(char *)dato);
      break;
    default:
      printf("  tipo desconocido\n");
      break;
  }
}

int main() {
  printf("=== void* acepta cualquier tipo ===\n");

  int entero = 42;
  float decimal = 3.14f;
  double grande = 2.718281828;
  char letra = 'X';

  void *generico;

  generico = &entero;    // OK: void* acepta int*
  printf("Apunta a entero:\n");
  printf("  *(int *)generico = %d\n", *(int *)generico);

  generico = &decimal;   // OK: void* acepta float*
  printf("Apunta a decimal:\n");
  printf("  *(float *)generico = %.2f\n", *(float *)generico);

  generico = &grande;    // OK: void* acepta double*
  printf("Apunta a grande:\n");
  printf("  *(double *)generico = %.6f\n", *(double *)generico);

  // NO puedes desreferenciar sin cast:
  // printf("%d", *generico);  // ERROR: el compilador no sabe el tamaño

  printf("\n=== Funcion generica con void* ===\n");
  imprimir_generico(&entero, 'i');
  imprimir_generico(&decimal, 'f');
  imprimir_generico(&grande, 'd');
  imprimir_generico(&letra, 'c');

  printf("\n=== sizeof(void*) ===\n");
  printf("sizeof(void*)   = %zu bytes\n", sizeof(void *));
  printf("sizeof(int*)    = %zu bytes\n", sizeof(int *));
  printf("(Mismo tamano: un puntero siempre es una direccion)\n");

  // Nota: void* es cómo malloc te devuelve memoria:
  // void *malloc(size_t size);
  // Tú haces cast al tipo que necesitas:
  // int *arr = (int *)malloc(10 * sizeof(int));
  // Lo veremos en detalle en el módulo 07.

  return 0;
}
