#include <stdio.h>

int main() {
  // Un array de punteros es un array donde cada elemento es un puntero.
  // Caso de uso más común: array de strings (char*[]).

  // Array de punteros a int
  printf("=== Array de punteros a int ===\n");
  int a = 10, b = 20, c = 30, d = 40;
  int *ptrs[4] = {&a, &b, &c, &d};

  for (int i = 0; i < 4; i++) {
    printf("  ptrs[%d] = %p -> *ptrs[%d] = %d\n", i, (void *)ptrs[i], i,
           *ptrs[i]);
  }

  // Modificar a través del array de punteros
  *ptrs[1] = 999;
  printf("\nDespues de *ptrs[1] = 999: b = %d\n", b);

  // Array de strings (el uso más común de char*[])
  printf("\n=== Array de strings (char *[]) ===\n");
  const char *dias[] = {"Lunes", "Martes", "Miercoles", "Jueves", "Viernes",
                        "Sabado", "Domingo"};
  int n_dias = sizeof(dias) / sizeof(dias[0]);

  for (int i = 0; i < n_dias; i++) {
    printf("  dias[%d] = \"%s\"\n", i, dias[i]);
  }

  // Cada dias[i] es un puntero a la primera letra de cada string
  printf("\n=== Direcciones de cada string ===\n");
  for (int i = 0; i < n_dias; i++) {
    printf("  dias[%d] = %p (primer char: '%c')\n", i, (void *)dias[i],
           dias[i][0]);
  }

  // Diferencia clave:
  // char dias[7][10]  -> Matriz 2D: 7 filas de 10 chars (70 bytes contiguos)
  // char *dias[7]     -> Array de 7 punteros: cada uno apunta a un string literal
  //                      (los strings pueden tener longitudes distintas)

  printf("\n=== sizeof ===\n");
  printf("sizeof(dias)    = %zu bytes (7 punteros de 8 bytes)\n",
         sizeof(dias));
  printf("sizeof(dias[0]) = %zu bytes (un puntero)\n", sizeof(dias[0]));

  return 0;
}
