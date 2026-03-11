#include <stdio.h>

// Hay 3 combinaciones de const con punteros.
// Es una de las peculiaridades más confusas de C.

// 1. Puntero a dato constante: const int *ptr
//    "Puedo cambiar a DÓNDE apunta, pero NO el valor apuntado"
void leer_solo(const int *ptr) {
  printf("  Leyendo: %d\n", *ptr);
  // *ptr = 99;  // ERROR DE COMPILACIÓN: el dato es const
}

int main() {
  printf("=== 1. const int *ptr (dato constante) ===\n");
  printf("  No puedes modificar el valor a traves del puntero.\n");
  printf("  Pero puedes redirigir el puntero a otra variable.\n\n");

  int x = 10, y = 20;
  const int *p1 = &x;  // p1 apunta a x (lectura solamente)

  printf("  *p1 = %d (leyendo x)\n", *p1);
  // *p1 = 99;  // ERROR: no puedes escribir a traves de p1
  p1 = &y;      // OK: puedes cambiar a dónde apunta
  printf("  *p1 = %d (ahora apunta a y)\n", *p1);
  leer_solo(&x);

  printf("=== 2. int *const ptr (puntero constante) ===\n");
  printf("  No puedes cambiar a donde apunta.\n");
  printf("  Pero puedes modificar el valor apuntado.\n\n");

  int a = 100;
  int *const p2 = &a;  // p2 SIEMPRE apunta a 'a', no se puede redirigir

  printf("  *p2 = %d\n", *p2);
  *p2 = 200;    // OK: puedes modificar el valor
  printf("  *p2 = %d (modificado a 200)\n", *p2);
  // p2 = &y;   // ERROR: no puedes redirigir p2

  printf("\n=== 3. const int *const ptr (ambos constantes) ===\n");
  printf("  No puedes ni redirigir ni modificar. Solo lectura total.\n\n");

  int z = 42;
  const int *const p3 = &z;

  printf("  *p3 = %d\n", *p3);
  // *p3 = 99;  // ERROR: dato es const
  // p3 = &y;   // ERROR: puntero es const

  // Resumen mnemotécnico:
  // Lee de DERECHA a IZQUIERDA:
  // const int *ptr    -> ptr es un puntero a (int const) -> dato constante
  // int *const ptr    -> ptr es (const puntero) a int    -> puntero constante
  // const int *const  -> ambos constantes

  printf("\n=== Resumen ===\n");
  printf("const int *ptr       -> dato protegido, puntero libre\n");
  printf("int *const ptr       -> puntero fijo, dato modificable\n");
  printf("const int *const ptr -> todo protegido (solo lectura)\n");

  return 0;
}
