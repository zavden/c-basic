#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// errno y perror: el sistema de errores de C.
// Cuando fopen, malloc, etc. fallan, ponen un código en errno.
// perror y strerror convierten ese código a un mensaje legible.

int main() {
  printf("=== errno, perror y strerror ===\n\n");

  // 1. perror: imprime mensaje de error del sistema
  printf("--- 1. perror ---\n");
  FILE *fp = fopen("/archivo/imposible/no/existe.txt", "r");
  if (fp == NULL) {
    perror("  fopen");
    // Imprime: "  fopen: No such file or directory"
  }

  // 2. errno: variable global con el código de error
  printf("\n--- 2. errno ---\n");
  fp = fopen("/etc/shadow", "r");  // Normalmente sin permisos
  if (fp == NULL) {
    printf("  errno = %d\n", errno);
    printf("  Significado: %s\n", strerror(errno));
    // strerror convierte errno a string
  } else {
    printf("  (se pudo abrir /etc/shadow - raro)\n");
    fclose(fp);
  }

  // 3. Códigos comunes
  printf("\n--- 3. Codigos de errno comunes ---\n");
  printf("  ENOENT (%d) = %s\n", 2, strerror(2));   // No such file
  printf("  EACCES (%d) = %s\n", 13, strerror(13));  // Permission denied
  printf("  ENOMEM (%d) = %s\n", 12, strerror(12));  // Out of memory
  printf("  EEXIST (%d) = %s\n", 17, strerror(17));  // File exists
  printf("  EINVAL (%d) = %s\n", 22, strerror(22));  // Invalid argument

  // 4. Patrón: mensaje personalizado + error del sistema
  printf("\n--- 4. Patron: mensaje + perror ---\n");
  const char *ruta = "/tmp/directorio_fake/datos.txt";
  fp = fopen(ruta, "w");
  if (fp == NULL) {
    fprintf(stderr, "  Error: no se pudo crear '%s': %s\n",
            ruta, strerror(errno));
    // Más informativo que solo perror
  }

  // 5. Resetear errno
  printf("\n--- 5. Resetear errno ---\n");
  errno = 0;  // Siempre resetear antes de una operación
  fp = fopen("/tmp/test_errno.txt", "w");
  if (fp != NULL) {
    fprintf(fp, "test\n");
    fclose(fp);
    printf("  Escritura OK, errno = %d (sin error)\n", errno);
  }

  // 6. errno con strtol
  printf("\n--- 6. errno con strtol ---\n");
  const char *tests[] = {"42", "99999999999999999999", "abc"};
  for (int i = 0; i < 3; i++) {
    errno = 0;
    char *end;
    long val = strtol(tests[i], &end, 10);
    printf("  strtol(\"%s\"): val=%ld", tests[i], val);
    if (errno == ERANGE) {
      printf(", ERROR: %s", strerror(errno));
    } else if (*end != '\0') {
      printf(", ERROR: texto invalido '%s'", end);
    } else {
      printf(", OK");
    }
    printf("\n");
  }

  // 7. Función con manejo de errores completo
  printf("\n--- 7. Ejemplo completo ---\n");
  ruta = "/tmp/test_errno.txt";
  fp = fopen(ruta, "r");
  if (fp == NULL) {
    int err = errno;  // Guardar inmediatamente (otras funciones pueden cambiar errno)
    fprintf(stderr, "  [ERROR %d] %s: %s\n", err, ruta, strerror(err));
    // No retornamos - seguimos con el ejemplo
  } else {
    char buf[100];
    if (fgets(buf, sizeof(buf), fp) != NULL) {
      buf[strcspn(buf, "\n")] = '\0';
      printf("  Leido: \"%s\"\n", buf);
    }
    fclose(fp);
  }

  printf("\n=== Reglas ===\n");
  printf("1. errno = 0 ANTES de la operacion.\n");
  printf("2. Guardar errno inmediatamente despues del error.\n");
  printf("3. Usar strerror(errno) o perror() para el mensaje.\n");
  printf("4. Incluir contexto: que archivo, que operacion.\n");

  return 0;
}
