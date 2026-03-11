#include <stdio.h>
#include <string.h>

int main() {
  // En Python: resultado = s1 + " " + s2
  // En C: necesitas funciones y un buffer con espacio suficiente.

  // strcat: concatena src al final de dest (busca \0 de dest y copia ahí)
  printf("=== strcat (simple pero peligroso) ===\n");
  char saludo[30] = "Hola";  // Debe haber espacio para todo
  printf("Antes:    \"%s\" (len=%zu)\n", saludo, strlen(saludo));

  strcat(saludo, " ");
  strcat(saludo, "mundo");
  printf("Despues:  \"%s\" (len=%zu)\n", saludo, strlen(saludo));

  strcat(saludo, "!");
  printf("Con '!':  \"%s\" (len=%zu)\n", saludo, strlen(saludo));

  // strncat: concatena máximo n caracteres (más seguro)
  printf("\n=== strncat (con limite) ===\n");
  char buffer[15] = "Hola";
  size_t espacio = sizeof(buffer) - strlen(buffer) - 1;  // Espacio disponible
  printf("buffer[15] = \"%s\", espacio disponible: %zu\n", buffer, espacio);

  strncat(buffer, " mundo cruel infinito", espacio);
  printf("Despues de strncat: \"%s\" (truncado al espacio disponible)\n",
         buffer);

  // snprintf: LA MEJOR OPCIÓN para construir strings
  printf("\n=== snprintf (seguro y recomendado) ===\n");
  char resultado[50];
  const char *nombre = "Ana";
  const char *apellido = "Garcia";
  int edad = 25;

  // Combina strings y números en una sola llamada
  int escrito = snprintf(resultado, sizeof(resultado),
                         "%s %s tiene %d anos", nombre, apellido, edad);

  printf("resultado = \"%s\"\n", resultado);
  printf("Caracteres escritos: %d\n", escrito);
  printf("Tamano del buffer: %zu\n", sizeof(resultado));

  // snprintf devuelve cuántos chars HABRÍA escrito (sin contar \0)
  // Si escrito >= sizeof(resultado), el string fue truncado
  if (escrito >= (int)sizeof(resultado)) {
    printf("ADVERTENCIA: string truncado!\n");
  } else {
    printf("String completo, sin truncar.\n");
  }

  // Ejemplo de truncamiento
  printf("\n=== Truncamiento con snprintf ===\n");
  char mini[10];
  int n = snprintf(mini, sizeof(mini), "Supercalifragilistico");
  printf("mini = \"%s\"\n", mini);
  printf("snprintf retorno %d, pero buffer es %zu -> %s\n", n,
         sizeof(mini), n >= (int)sizeof(mini) ? "TRUNCADO" : "OK");

  // Construir strings incrementalmente con snprintf
  printf("\n=== Construir string incrementalmente ===\n");
  char log_line[100];
  int pos = 0;
  pos += snprintf(log_line + pos, sizeof(log_line) - pos, "[INFO] ");
  pos += snprintf(log_line + pos, sizeof(log_line) - pos, "Usuario: %s | ", nombre);
  pos += snprintf(log_line + pos, sizeof(log_line) - pos, "Edad: %d", edad);
  printf("%s\n", log_line);

  return 0;
}
