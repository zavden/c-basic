#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Los strings con tamaño fijo (char buf[100]) no siempre son suficientes.
  // Con malloc puedes crear strings del tamaño exacto que necesitas.

  printf("=== String dinamico: copiar un string ===\n");

  const char *original = "Hola mundo desde el heap";
  size_t len = strlen(original);

  // Reservar espacio exacto: longitud + 1 (para el \0)
  char *copia = malloc(len + 1);
  if (copia == NULL) {
    printf("Error al reservar memoria\n");
    return 1;
  }

  // Copiar el contenido
  strcpy(copia, original);

  printf("Original: \"%s\" (en read-only data)\n", original);
  printf("Copia:    \"%s\" (en el heap, mutable)\n", copia);
  printf("Longitud: %zu, Bytes reservados: %zu\n", len, len + 1);

  // La copia es mutable (está en el heap)
  copia[0] = 'M';
  printf("Modificada: \"%s\"\n", copia);

  free(copia);
  copia = NULL;

  // Función strdup (POSIX, no estándar C pero muy común en Linux)
  printf("\n=== strdup: malloc + strcpy en una sola llamada ===\n");
  // strdup hace internamente: malloc(strlen(s)+1) + strcpy
  // El llamante DEBE hacer free del resultado

  char *dup = strdup("Duplicado con strdup");
  if (dup == NULL) return 1;
  printf("strdup: \"%s\"\n", dup);
  free(dup);
  dup = NULL;

  // Construir un string dinámico con snprintf
  printf("\n=== Construir string dinamico con snprintf ===\n");
  const char *nombre = "Ana";
  int edad = 25;

  // Primero: calcular cuántos bytes necesitamos
  int necesarios = snprintf(NULL, 0, "%s tiene %d anos", nombre, edad);
  // snprintf con NULL y 0 solo calcula la longitud sin escribir

  // Reservar espacio exacto
  char *mensaje = malloc(necesarios + 1);
  if (mensaje == NULL) return 1;

  // Construir el string
  snprintf(mensaje, necesarios + 1, "%s tiene %d anos", nombre, edad);
  printf("Mensaje: \"%s\" (%d bytes)\n", mensaje, necesarios);

  free(mensaje);
  mensaje = NULL;

  // Leer un string del usuario con tamaño dinámico
  printf("\n=== Leer string del usuario ===\n");
  char buffer[256];
  printf("Escribe algo: ");
  if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
    buffer[strcspn(buffer, "\n")] = '\0';

    // Crear copia exacta en el heap
    char *entrada = malloc(strlen(buffer) + 1);
    if (entrada == NULL) return 1;
    strcpy(entrada, buffer);

    printf("Guardado en heap: \"%s\" (%zu bytes exactos)\n", entrada,
           strlen(entrada) + 1);

    free(entrada);
  }

  return 0;
}
