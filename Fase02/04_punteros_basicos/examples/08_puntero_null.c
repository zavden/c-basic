#include <stdio.h>
#include <stdlib.h>

// Función segura: verifica NULL antes de usar el puntero
void imprimir_seguro(int *ptr) {
  if (ptr == NULL) {
    printf("  [ERROR] Puntero es NULL, no se puede leer.\n");
    return;
  }
  printf("  Valor = %d\n", *ptr);
}

int main() {
  // NULL es una constante que significa "este puntero no apunta a nada".
  // Equivale a None en Python.

  int *ptr = NULL;

  printf("=== Puntero inicializado a NULL ===\n");
  printf("ptr = %p\n", (void *)ptr);

  // Verificar antes de usar
  if (ptr == NULL) {
    printf("ptr es NULL, no lo vamos a desreferenciar.\n");
  }

  // Ahora le damos algo a donde apuntar
  int x = 42;
  ptr = &x;
  printf("\nDespues de ptr = &x:\n");
  printf("ptr = %p, *ptr = %d\n", (void *)ptr, *ptr);

  // Patrón de función segura
  printf("\n=== Funcion segura con verificacion NULL ===\n");
  int valor = 100;
  printf("Con puntero valido:\n");
  imprimir_seguro(&valor);
  printf("Con puntero NULL:\n");
  imprimir_seguro(NULL);

  // Comparaciones con NULL
  printf("\n=== Formas de comparar con NULL ===\n");
  int *p1 = NULL;
  int *p2 = &x;

  // Forma explícita (recomendada para claridad):
  if (p1 == NULL) {
    printf("p1 es NULL (comparacion explicita)\n");
  }

  // Forma implícita (funciona porque NULL es 0, y 0 es falso):
  if (!p1) {
    printf("p1 es NULL (forma implicita con !)\n");
  }

  // Verificar que NO es NULL:
  if (p2 != NULL) {
    printf("p2 apunta a algo valido: %d\n", *p2);
  }

  if (p2) {  // Forma corta: "si p2 apunta a algo"
    printf("p2 es valido (forma implicita)\n");
  }

  return 0;
}
