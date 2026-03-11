#include <stdio.h>

int main() {
  // Un puntero es una variable que guarda una DIRECCIÓN de memoria.
  // Se declara con * entre el tipo y el nombre.

  int x = 42;
  int *ptr = &x;  // ptr guarda la dirección de x

  printf("=== La variable ===\n");
  printf("x     = %d\n", x);        // El valor de x
  printf("&x    = %p\n", (void *)&x);  // La dirección de x

  printf("\n=== El puntero ===\n");
  printf("ptr   = %p\n", (void *)ptr);    // El valor de ptr (= dirección de x)
  printf("&ptr  = %p\n", (void *)&ptr);   // La dirección del puntero en sí

  // ptr y &x son lo mismo: la dirección donde vive x
  if (ptr == &x) {
    printf("\nptr == &x -> SI, apuntan al mismo sitio.\n");
  }

  // El puntero ocupa 8 bytes en un sistema de 64 bits,
  // sin importar el tipo al que apunte.
  printf("\nsizeof(int)   = %zu bytes (el dato)\n", sizeof(int));
  printf("sizeof(int *) = %zu bytes (el puntero)\n", sizeof(int *));

  // Distintas formas de escribir la declaración (todas equivalentes):
  // int *ptr;   <- Estilo más común y recomendado
  // int* ptr;   <- Pone el * junto al tipo
  // int * ptr;  <- Con espacio a ambos lados
  // Las tres declaran lo mismo: ptr es un puntero a int.

  return 0;
}
