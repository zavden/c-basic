#include <stdio.h>

// Este archivo recopila los errores más comunes con punteros.
// Todos están COMENTADOS para que no crasheen.
// Descomenta uno a la vez para ver qué pasa.

void error_1_sin_ampersand(void) {
  printf("--- Error 1: Olvidar & con scanf ---\n");
  int x;
  // scanf("%d", x);    // MAL: pasa el valor de x (basura) como dirección
  scanf("%d", &x);      // BIEN: pasa la dirección de x
  printf("  Leido: %d\n\n", x);
}

void error_2_confusion_estrella(void) {
  printf("--- Error 2: Confundir * en declaracion vs uso ---\n");

  int x = 42;
  int *ptr = &x;    // * aquí es declaración (ptr es puntero)

  // Incorrecto (intentar redeclarar):
  // *ptr = &x;     // Error lógico: *ptr asigna un VALOR, no una dirección

  // Correcto:
  printf("  *ptr = %d (desreferencia: lee valor)\n", *ptr);
  printf("  ptr  = %p (sin *: la dirección almacenada)\n\n", (void *)ptr);
}

void error_3_tamanio_en_funcion(void) {
  printf("--- Error 3: sizeof pierde el tamano del array ---\n");

  int arr[] = {1, 2, 3, 4, 5};
  printf("  sizeof(arr) en main = %zu bytes (correcto: 20)\n", sizeof(arr));

  // Si pasas arr a una función, sizeof dará 8 (tamaño del puntero)
  // porque el array "decae" a puntero.
  // Por eso siempre hay que pasar el tamaño como argumento extra.
  printf("  Solucion: siempre pasar tamano como parametro extra.\n\n");
}

int main() {
  printf("============================\n");
  printf("  CATALOGO DE ERRORES CON\n");
  printf("  PUNTEROS EN C\n");
  printf("============================\n\n");

  // Error 1: Olvidar & en scanf
  // (Comentado porque requiere input del usuario)
  // error_1_sin_ampersand();

  // Error 2: Confundir * en declaración vs uso
  error_2_confusion_estrella();

  // Error 3: sizeof y arrays en funciones
  error_3_tamanio_en_funcion();

  // Error 4: Desreferenciar NULL
  printf("--- Error 4: Desreferenciar NULL ---\n");
  int *ptr_null = NULL;
  // *ptr_null = 42;  // CRASH: Segmentation fault
  printf("  ptr_null = %p (es NULL, no lo desreferenciamos)\n\n",
         (void *)ptr_null);

  // Error 5: Puntero sin inicializar
  printf("--- Error 5: Puntero sin inicializar ---\n");
  // int *ptr_basura;
  // *ptr_basura = 42;  // COMPORTAMIENTO INDEFINIDO
  printf("  Solucion: siempre inicializar a NULL o a &variable.\n\n");

  // Error 6: Devolver dirección de variable local
  printf("--- Error 6: Dangling pointer (puntero colgante) ---\n");
  printf("  No devuelvas &variable_local desde una funcion.\n");
  printf("  La variable se destruye al retornar -> puntero invalido.\n\n");

  // Error 7: Confundir ptr y *ptr al asignar
  printf("--- Error 7: ptr vs *ptr ---\n");
  int a = 10, b = 20;
  int *p = &a;
  printf("  p  = &a -> *p = %d\n", *p);
  p = &b;     // Cambia A DÓNDE apunta (ahora apunta a b)
  printf("  p  = &b -> *p = %d (redirigio el puntero)\n", *p);
  *p = 99;    // Cambia el VALOR en la dirección apuntada (modifica b)
  printf("  *p = 99 -> b = %d (modifico el valor apuntado)\n\n", b);

  // Resumen
  printf("============================\n");
  printf("  REGLAS DE ORO\n");
  printf("============================\n");
  printf("1. Siempre inicializa punteros (NULL o &var)\n");
  printf("2. Verifica != NULL antes de desreferenciar\n");
  printf("3. No devuelvas &local desde funciones\n");
  printf("4. Usa & para pasar direcciones, * para leer/escribir valores\n");
  printf("5. Pasa el tamano del array como parametro extra\n");

  return 0;
}
