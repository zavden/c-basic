#include <stdio.h>
#include <string.h>

int main() {
  // Format string vulnerability: pasar entrada del usuario como
  // primer argumento de printf permite leer/escribir el stack.

  printf("=== Format String Vulnerability ===\n\n");

  // Variable "secreta" en el stack
  int secreto = 0xDEADBEEF;
  char password[] = "s3cr3t0";

  // Simulamos entrada del usuario
  char user_input[100];

  // --- VULNERABLE ---
  printf("--- Codigo VULNERABLE ---\n");
  printf("  char *input = get_input();\n");
  printf("  printf(input);  // MAL: input es el FORMAT STRING\n\n");

  // Si el usuario escribe "%x %x %x %x":
  strcpy(user_input, "Intento con formato: %x %x %x %x");
  printf("  Input del 'atacante': \"%s\"\n", user_input);
  printf("  printf(input) imprimiria: ");
  // NO ejecutamos printf(user_input) intencionalmente por seguridad
  // Pero mostramos qué pasaría:
  printf("valores del stack en hexadecimal\n");
  printf("  → El atacante puede ver variables locales, direcciones, etc.\n\n");

  // Si el usuario escribe "%s":
  printf("  Con input = \"%%s\": printf intenta leer un string\n");
  printf("  de una direccion que esta en el stack.\n");
  printf("  Si la direccion no es valida → Segmentation fault.\n\n");

  // Si el usuario escribe "%n":
  printf("  Con input = \"%%n\": printf ESCRIBE en memoria\n");
  printf("  el numero de bytes impresos hasta ese punto.\n");
  printf("  → Permite ESCRITURA ARBITRARIA en memoria.\n\n");

  // --- SEGURO ---
  printf("--- Codigo SEGURO ---\n");
  printf("  printf(\"%%s\", input);  // BIEN: input es solo DATO\n\n");

  // Demostración segura
  strcpy(user_input, "Hola %x %x %n peligroso");
  printf("Input malicioso: \"%s\"\n", user_input);
  printf("Con printf(\"%%s\", input): %s\n", user_input);
  printf("→ Los %%x y %%n se imprimen LITERALMENTE, no se interpretan.\n\n");

  // Verificar que el secreto sigue intacto
  printf("secreto = 0x%X (no fue expuesto)\n", secreto);
  printf("password = \"%s\" (no fue expuesta)\n\n", password);

  printf("=== Regla absoluta ===\n");
  printf("NUNCA:  printf(user_string);\n");
  printf("SIEMPRE: printf(\"%%s\", user_string);\n");
  printf("\nCompila con: gcc -Wformat -Wformat-security programa.c\n");
  printf("GCC te avisara si usas un formato no literal.\n");

  return 0;
}
