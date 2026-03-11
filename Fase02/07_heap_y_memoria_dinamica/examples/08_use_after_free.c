#include <stdio.h>
#include <stdlib.h>

int main() {
  // Use-after-free: usar un puntero DESPUÉS de liberar su memoria.
  // La memoria puede haber sido reasignada a otro malloc.
  // Resultado: leer basura, corromper datos ajenos, o crash.

  printf("=== Use-After-Free (demostración segura) ===\n\n");

  int *ptr = malloc(sizeof(int));
  if (ptr == NULL) return 1;

  *ptr = 42;
  printf("1. Reservado y asignado: *ptr = %d\n", *ptr);

  free(ptr);
  printf("2. Liberado.\n");

  // === USE-AFTER-FREE: NUNCA HAGAS ESTO ===
  // printf("*ptr = %d\n", *ptr);  // Lee memoria ya liberada
  // Puede:
  //   a) Imprimir 42 (la memoria aún no fue reutilizada, por suerte)
  //   b) Imprimir basura (otro malloc reutilizó el espacio)
  //   c) Crash (el sistema protegió esa página)

  // *ptr = 99;  // Escribe en memoria ya liberada
  // Puede sobrescribir datos de otro malloc → corrupción silenciosa

  printf("3. Si leyeramos *ptr ahora:\n");
  printf("   -> Podria dar 42 (casualidad), basura, o crash.\n");
  printf("   -> Es COMPORTAMIENTO INDEFINIDO.\n\n");

  // === POR QUÉ ES TAN PELIGROSO ===
  printf("=== Por que es tan peligroso ===\n");

  int *bloque1 = malloc(sizeof(int));
  if (bloque1 == NULL) return 1;
  *bloque1 = 111;
  printf("bloque1 = %p, *bloque1 = %d\n", (void *)bloque1, *bloque1);

  free(bloque1);
  // bloque1 es ahora dangling pointer

  // Otro malloc puede reutilizar el mismo espacio
  int *bloque2 = malloc(sizeof(int));
  if (bloque2 == NULL) return 1;
  *bloque2 = 222;
  printf("bloque2 = %p, *bloque2 = %d\n", (void *)bloque2, *bloque2);

  // Si bloque1 y bloque2 tienen la misma dirección:
  if (bloque1 == bloque2) {
    printf("\nbloque1 y bloque2 comparten la misma direccion!\n");
    printf("Si usaramos *bloque1, estariamos leyendo/escribiendo\n");
    printf("los datos de bloque2 sin saberlo.\n");
  } else {
    printf("\nEn este caso tienen direcciones distintas,\n");
    printf("pero en un programa real esto puede pasar.\n");
  }

  // === PREVENCIÓN ===
  printf("\n=== Prevencion ===\n");
  printf("1. Siempre: ptr = NULL despues de free(ptr)\n");
  printf("2. Nunca acceder a memoria tras free\n");
  printf("3. Documentar quien es dueno de cada bloque\n");
  printf("4. Usar Valgrind/AddressSanitizer para detectar\n");

  free(bloque2);

  return 0;
}
