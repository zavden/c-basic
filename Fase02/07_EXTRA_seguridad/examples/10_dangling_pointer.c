#include <stdio.h>
#include <stdlib.h>

// Un dangling pointer es un puntero que apunta a memoria que ya no es válida.
// Usarlo es COMPORTAMIENTO INDEFINIDO: puede funcionar, dar basura, o crashear.

// ERROR CLASICO 1: devolver dirección de variable local
// La variable local se destruye al retornar → el puntero apunta a basura.
/*
int *crear_valor_MAL() {
    int x = 42;
    return &x;  // WARNING: address of local variable returned
    // x se destruye aquí. El puntero que devolvemos es dangling.
}
*/

// CORRECTO: reservar en el heap (el llamante hace free)
int *crear_valor_BIEN() {
  int *p = malloc(sizeof(int));
  if (p == NULL) return NULL;
  *p = 42;
  return p;  // La memoria del heap persiste después de retornar
}

int main() {
  printf("=== Dangling Pointers ===\n\n");

  // Caso 1: Devolver dirección de variable local
  printf("--- Caso 1: Devolver &variable_local ---\n");
  printf("  int *crear() { int x=42; return &x; }  // DANGLING!\n");
  printf("  x se destruye al retornar. El puntero apunta al vacio.\n");
  printf("  GCC avisa: 'address of local variable returned'\n\n");

  // Versión correcta
  int *valor = crear_valor_BIEN();
  if (valor != NULL) {
    printf("  Correcto (heap): *valor = %d\n", *valor);
    free(valor);
    valor = NULL;
  }

  // Caso 2: Usar puntero después de free
  printf("\n--- Caso 2: Use-after-free ---\n");
  int *ptr = malloc(sizeof(int));
  if (ptr == NULL) return 1;
  *ptr = 99;
  printf("  Antes de free: *ptr = %d\n", *ptr);

  free(ptr);
  // ptr es ahora un dangling pointer
  printf("  Despues de free: ptr = %p (dangling, NO usar)\n", (void *)ptr);
  // printf("  *ptr = %d\n", *ptr);  // UB: podría dar 99, basura, o crash

  ptr = NULL;  // Ahora es seguro
  printf("  Despues de NULL: ptr = %p (seguro)\n\n", (void *)ptr);

  // Caso 3: Puntero a bloque de un scope que terminó
  printf("--- Caso 3: Puntero a scope terminado ---\n");
  int *pscope = NULL;
  {
    int local = 777;
    pscope = &local;
    printf("  Dentro del bloque: *pscope = %d\n", *pscope);
  }
  // local se destruyó al salir del bloque
  printf("  Fuera del bloque: pscope es dangling.\n");
  printf("  *pscope podria dar 777 (suerte) o basura.\n\n");

  // Caso 4: Dos punteros al mismo bloque
  printf("--- Caso 4: Alias peligroso ---\n");
  int *a = malloc(sizeof(int));
  if (a == NULL) return 1;
  int *b = a;  // b es un alias de a
  *a = 123;
  printf("  *a = %d, *b = %d (mismo bloque)\n", *a, *b);

  free(a);
  a = NULL;
  // b sigue apuntando al bloque liberado: DANGLING
  printf("  Despues de free(a): a = NULL, b = %p (DANGLING!)\n",
         (void *)b);
  printf("  Solucion: documentar quien es 'dueno' del bloque.\n");

  printf("\n=== Prevencion ===\n");
  printf("1. Nunca devolver &variable_local. Usa malloc.\n");
  printf("2. ptr = NULL despues de free(ptr).\n");
  printf("3. No crear alias innecesarios.\n");
  printf("4. Documentar ownership de cada bloque.\n");

  return 0;
}
