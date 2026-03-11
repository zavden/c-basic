#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Stack canaries: protección del compilador contra buffer overflow.
// GCC pone un valor "canario" entre los buffers y la dirección de retorno.
// Si un overflow sobrescribe el canario, el programa aborta antes de retornar.

// Simulación conceptual de un canario manual.
// (Los canarios reales los pone GCC automáticamente con -fstack-protector)

#define CANARIO_VALOR 0xDEADBEEF

void funcion_protegida(const char *input) {
  // Simulación: canario manual antes del buffer
  unsigned int canario = CANARIO_VALOR;
  char buffer[8];

  printf("  Canario antes:  0x%X\n", canario);
  printf("  Input: \"%s\" (len=%zu)\n", input, strlen(input));

  // Copia segura (en un código vulnerable sería strcpy sin límite)
  strncpy(buffer, input, sizeof(buffer) - 1);
  buffer[sizeof(buffer) - 1] = '\0';

  printf("  Buffer: \"%s\"\n", buffer);
  printf("  Canario despues: 0x%X\n", canario);

  // Verificar canario
  if (canario != CANARIO_VALOR) {
    printf("  *** STACK SMASHING DETECTED ***\n");
    printf("  El canario fue modificado: el buffer fue desbordado.\n");
    printf("  En un programa real, abort() se llamaria aqui.\n");
    // abort();
  } else {
    printf("  Canario intacto: no hubo overflow.\n");
  }
}

int main() {
  printf("=== Stack Canaries ===\n\n");

  // Entrada que cabe
  printf("--- Input que cabe en el buffer ---\n");
  funcion_protegida("Hola");

  // Entrada larga (pero usamos strncpy, así que no hay overflow real)
  printf("\n--- Input largo (protegido con strncpy) ---\n");
  funcion_protegida("AAAAAAAAAAAAAAAAAA");

  // Explicación
  printf("\n=== Como funciona en GCC ===\n\n");
  printf("GCC con -fstack-protector:\n\n");
  printf("  1. Al entrar a la funcion, GCC pone un valor aleatorio\n");
  printf("     (canario) entre los buffers y la direccion de retorno.\n\n");
  printf("  2. Al salir de la funcion, GCC verifica que el canario\n");
  printf("     no ha cambiado.\n\n");
  printf("  3. Si cambio → el programa aborta con:\n");
  printf("     '*** stack smashing detected ***: terminated'\n\n");

  printf("Compilar con proteccion:\n");
  printf("  gcc -fstack-protector-strong programa.c\n");
  printf("  gcc -fstack-protector-all programa.c  (todas las funciones)\n\n");

  printf("Protecciones adicionales del sistema (Linux Debian):\n");
  printf("  ASLR:  Las direcciones cambian cada ejecucion.\n");
  printf("         cat /proc/sys/kernel/randomize_va_space\n");
  printf("  NX:    El stack no es ejecutable.\n");
  printf("  PIE:   El ejecutable tiene direcciones aleatorias.\n");

  return 0;
}
