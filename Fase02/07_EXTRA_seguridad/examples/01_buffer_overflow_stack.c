#include <stdio.h>
#include <string.h>

int main() {
  // Demostración de buffer overflow en el stack.
  // strcpy sin verificar tamaño puede sobrescribir variables vecinas.

  printf("=== Buffer Overflow en el Stack ===\n\n");

  // Estas variables están contiguas en el stack
  char password[8] = "secreto";
  char buffer[8] = "";

  printf("Estado inicial:\n");
  printf("  buffer   = \"%s\" (en %p)\n", buffer, (void *)buffer);
  printf("  password = \"%s\" (en %p)\n", password, (void *)password);
  printf("  Distancia: %td bytes\n\n", (char *)password - buffer);

  // Copia segura: cabe en el buffer
  strncpy(buffer, "Hola", sizeof(buffer) - 1);
  buffer[sizeof(buffer) - 1] = '\0';

  printf("Despues de copia segura (\"Hola\"):\n");
  printf("  buffer   = \"%s\"\n", buffer);
  printf("  password = \"%s\" (intacta)\n\n", password);

  // Si usaramos strcpy sin límite con un string largo:
  // strcpy(buffer, "AAAAAAAAAAAAAAAAAA");
  // Los bytes extra sobrescribirían 'password' y potencialmente
  // la dirección de retorno del stack.

  printf("=== Que pasaria con strcpy sin limite ===\n");
  printf("  strcpy(buffer, \"AAAAAAAAAAAA\");\n");
  printf("  buffer tiene 8 bytes, el string tiene 12+.\n");
  printf("  Los bytes extra sobrescriben 'password' y mas alla.\n");
  printf("  Resultado: corrupcion de datos, crash, o exploit.\n\n");

  // Forma CORRECTA: siempre usar funciones con límite
  printf("=== Forma correcta ===\n");
  const char *input_largo = "Este input es demasiado largo para el buffer";

  // Opción 1: strncpy + terminador manual
  strncpy(buffer, input_largo, sizeof(buffer) - 1);
  buffer[sizeof(buffer) - 1] = '\0';
  printf("  strncpy: \"%s\" (truncado, seguro)\n", buffer);

  // Opción 2: snprintf (mejor opción)
  snprintf(buffer, sizeof(buffer), "%s", input_largo);
  printf("  snprintf: \"%s\" (truncado, seguro)\n", buffer);

  printf("\n  password sigue intacta: \"%s\"\n", password);

  return 0;
}
