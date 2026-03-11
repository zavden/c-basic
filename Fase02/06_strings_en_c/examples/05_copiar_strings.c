#include <stdio.h>
#include <string.h>

int main() {
  // En C no puedes hacer: destino = origen (eso copia el puntero, no el string)
  // Necesitas strcpy o strncpy para copiar el contenido.

  // strcpy: copia hasta encontrar \0 (sin verificar tamaño)
  printf("=== strcpy (simple pero peligroso) ===\n");
  char destino[20];
  strcpy(destino, "Hola mundo");
  printf("destino = \"%s\"\n", destino);

  // Sobrescribir con otro string
  strcpy(destino, "Adios");
  printf("destino = \"%s\" (sobrescrito)\n", destino);

  // strncpy: copia máximo n caracteres (más seguro)
  printf("\n=== strncpy (con limite) ===\n");
  char buffer[8];

  // Copia máximo 7 caracteres (dejando espacio para \0)
  strncpy(buffer, "Hola mundo cruel", sizeof(buffer) - 1);
  buffer[sizeof(buffer) - 1] = '\0';  // strncpy NO garantiza \0
  printf("buffer = \"%s\" (truncado a %zu chars)\n", buffer, strlen(buffer));

  // OJO: strncpy tiene una peculiaridad
  // Si el origen es más corto que n, rellena con \0 hasta n
  printf("\n=== Peculiaridad de strncpy ===\n");
  char buf2[10];
  strncpy(buf2, "AB", sizeof(buf2));
  printf("Despues de strncpy(buf2, \"AB\", 10):\n");
  for (int i = 0; i < 10; i++) {
    printf("  buf2[%d] = %d ('%c')\n", i, buf2[i],
           buf2[i] >= 32 ? buf2[i] : '.');
  }
  printf("(Rellena con \\0 hasta completar 10 bytes)\n");

  // Por qué NO puedes usar = para copiar strings
  printf("\n=== Por que = no funciona ===\n");
  char original[] = "Hola";
  // char copia[] = original;  // ERROR DE COMPILACIÓN
  // Solo se puede inicializar con literales, no con variables

  char *ptr = original;  // Esto NO copia, apunta al mismo lugar
  printf("original = \"%s\" (%p)\n", original, (void *)original);
  printf("ptr      = \"%s\" (%p)\n", ptr, (void *)ptr);
  printf("Son la MISMA direccion: modificar uno afecta al otro.\n");

  ptr[0] = 'M';
  printf("Despues de ptr[0]='M': original = \"%s\"\n", original);

  // La forma correcta: strcpy crea una COPIA independiente
  char copia[20];
  strcpy(copia, "Hola");
  copia[0] = 'M';
  printf("\nCon strcpy: original=\"%s\", copia=\"%s\" (independientes)\n",
         "Hola", copia);

  return 0;
}
