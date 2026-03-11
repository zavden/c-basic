#include <stdio.h>

int main() {
  // Un puntero puede apuntar a otro puntero.
  // int*    -> puntero a un int
  // int**   -> puntero a un puntero a int (doble puntero)
  // int***  -> triple puntero (raro, pero existe)

  int x = 42;
  int *ptr = &x;       // ptr apunta a x
  int **pptr = &ptr;   // pptr apunta a ptr

  printf("=== Niveles de indirección ===\n");
  printf("x      = %d   (el valor)\n", x);
  printf("*ptr   = %d   (desref 1 nivel: ptr -> x)\n", *ptr);
  printf("**pptr = %d   (desref 2 niveles: pptr -> ptr -> x)\n", **pptr);

  printf("\n=== Direcciones ===\n");
  printf("&x     = %p  (direccion de x)\n", (void *)&x);
  printf("ptr    = %p  (ptr guarda la direccion de x)\n", (void *)ptr);
  printf("&ptr   = %p  (direccion de ptr)\n", (void *)&ptr);
  printf("pptr   = %p  (pptr guarda la direccion de ptr)\n", (void *)pptr);
  printf("*pptr  = %p  (desref pptr: el contenido de ptr = &x)\n",
         (void *)*pptr);

  // Diagrama:
  // pptr ──→ ptr ──→ x (42)
  // pptr contiene &ptr, ptr contiene &x, x contiene 42

  // Modificar x a través de **pptr
  printf("\n=== Modificar a traves de doble puntero ===\n");
  **pptr = 100;
  printf("Despues de **pptr = 100:\n");
  printf("  x    = %d\n", x);     // 100
  printf("  *ptr = %d\n", *ptr);  // 100

  // ¿Cuándo se usa int**?
  // 1. Funciones que necesitan modificar un puntero (no solo su valor)
  // 2. Arrays de strings: char** (array de punteros a char)
  // 3. Matrices dinámicas: int** como array de arrays
  // Lo veremos más adelante en arrays y strings.

  // Ejemplo práctico: función que reasigna un puntero
  printf("\n=== Reasignar puntero desde funcion (necesita **) ===\n");
  int a = 10, b = 20;
  int *mi_ptr = &a;
  printf("Antes:  *mi_ptr = %d (apunta a a)\n", *mi_ptr);

  // Para que una función cambie A DÓNDE apunta mi_ptr,
  // necesita recibir &mi_ptr (un int**)
  // Lo implementaremos en los próximos ejemplos.

  return 0;
}
