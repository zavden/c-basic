#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Macro de seguridad
#define FREE_SAFE(ptr) do { free(ptr); (ptr) = NULL; } while(0)

int main() {
  printf("============================================\n");
  printf("  RESUMEN: GESTION DE MEMORIA EN C\n");
  printf("============================================\n\n");

  // 1. malloc: reservar sin inicializar
  printf("=== 1. malloc ===\n");
  int *a = malloc(3 * sizeof(int));
  if (a == NULL) return 1;
  a[0] = 10; a[1] = 20; a[2] = 30;
  printf("malloc(3 ints): {%d, %d, %d}\n\n", a[0], a[1], a[2]);

  // 2. calloc: reservar e inicializar a cero
  printf("=== 2. calloc ===\n");
  int *b = calloc(3, sizeof(int));
  if (b == NULL) { free(a); return 1; }
  printf("calloc(3 ints): {%d, %d, %d} (todos cero)\n\n", b[0], b[1], b[2]);

  // 3. realloc: redimensionar
  printf("=== 3. realloc ===\n");
  int *temp = realloc(a, 5 * sizeof(int));
  if (temp == NULL) { free(a); free(b); return 1; }
  a = temp;
  a[3] = 40; a[4] = 50;
  printf("realloc(5 ints): {%d, %d, %d, %d, %d}\n\n",
         a[0], a[1], a[2], a[3], a[4]);

  // 4. Strings dinámicos
  printf("=== 4. String dinamico ===\n");
  const char *texto = "Memoria dinamica en C";
  char *copia = malloc(strlen(texto) + 1);
  if (copia == NULL) { free(a); free(b); return 1; }
  strcpy(copia, texto);
  printf("copia = \"%s\"\n\n", copia);

  // 5. free + NULL
  printf("=== 5. Liberar todo ===\n");
  FREE_SAFE(a);
  FREE_SAFE(b);
  FREE_SAFE(copia);
  printf("Todo liberado. a=%p, b=%p, copia=%p\n\n",
         (void *)a, (void *)b, (void *)copia);

  // Tabla resumen
  printf("============================================\n");
  printf("  FUNCION       | QUE HACE\n");
  printf("============================================\n");
  printf("  malloc(bytes)  | Reserva bytes (basura)\n");
  printf("  calloc(n, sz)  | Reserva n*sz bytes (ceros)\n");
  printf("  realloc(p, sz) | Redimensiona bloque\n");
  printf("  free(ptr)      | Libera bloque\n");
  printf("============================================\n\n");

  printf("  ERRORES         | PREVENCION\n");
  printf("============================================\n");
  printf("  Memory leak      | Siempre free()\n");
  printf("  Double free      | ptr = NULL tras free\n");
  printf("  Use-after-free   | ptr = NULL tras free\n");
  printf("  Buffer overflow  | Verificar limites\n");
  printf("  No inicializar   | Usar calloc o memset\n");
  printf("  No verificar NULL| Siempre if (ptr==NULL)\n");
  printf("============================================\n\n");

  printf("  HERRAMIENTAS\n");
  printf("============================================\n");
  printf("  Valgrind:          valgrind --leak-check=full ./prog\n");
  printf("  AddressSanitizer:  gcc -fsanitize=address prog.c\n");
  printf("============================================\n");

  return 0;
}
