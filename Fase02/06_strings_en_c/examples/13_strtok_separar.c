#include <stdio.h>
#include <string.h>

int main() {
  // strtok separa un string en "tokens" usando delimitadores.
  // Es el equivalente básico de str.split() de Python.
  // OJO: strtok MODIFICA el string original (reemplaza delimitadores por \0).

  printf("=== strtok: separar por espacios ===\n");
  char frase[] = "Aprender C es genial";
  printf("Original: \"%s\"\n\n", frase);

  // Primera llamada: pasa el string
  char *token = strtok(frase, " ");
  int i = 0;
  while (token != NULL) {
    printf("  Token %d: \"%s\"\n", i, token);
    // Siguientes llamadas: pasa NULL (strtok recuerda dónde quedó)
    token = strtok(NULL, " ");
    i++;
  }

  // El string original fue DESTRUIDO por strtok
  printf("\nDespues de strtok, frase = \"%s\" (solo queda el primer token)\n",
         frase);
  printf("(strtok reemplazo los espacios por \\0)\n");

  // Separar CSV (Comma-Separated Values)
  printf("\n=== strtok: separar CSV ===\n");
  char csv[] = "Ana,25,Madrid,ingeniera";
  printf("CSV: \"%s\"\n\n", csv);

  char *campo = strtok(csv, ",");
  const char *nombres_campo[] = {"Nombre", "Edad", "Ciudad", "Profesion"};
  i = 0;
  while (campo != NULL && i < 4) {
    printf("  %s: %s\n", nombres_campo[i], campo);
    campo = strtok(NULL, ",");
    i++;
  }

  // Múltiples delimitadores
  printf("\n=== Multiples delimitadores ===\n");
  char texto[] = "Hola, mundo! Como estas? Bien.";
  printf("Texto: \"%s\"\n\n", texto);

  token = strtok(texto, " ,!?."); // Cualquiera de estos es delimitador
  while (token != NULL) {
    printf("  \"%s\"\n", token);
    token = strtok(NULL, " ,!?.");
  }

  // Advertencias sobre strtok:
  printf("\n=== Advertencias sobre strtok ===\n");
  printf("1. MODIFICA el string original (no usar con literales const).\n");
  printf("2. No es thread-safe (usa estado interno global).\n");
  printf("3. No puede anidar llamadas (una sola cadena a la vez).\n");
  printf("4. Alternativa thread-safe: strtok_r (POSIX).\n");
  printf("5. Siempre trabaja sobre una COPIA si necesitas el original.\n");

  return 0;
}
