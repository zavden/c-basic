#include <stdio.h>
#include <string.h>

int main() {
  // Comparación directa de funciones inseguras vs seguras
  // para manipulación de strings.

  printf("=== Funciones inseguras vs seguras ===\n\n");

  char destino[10];

  // --- strcpy: NO verifica tamaño ---
  printf("--- strcpy (INSEGURO) ---\n");
  printf("  strcpy(buf, src) copia TODO src sin importar el tamano de buf.\n");
  // strcpy(destino, "Este texto es largo");  // OVERFLOW
  printf("  Si src > buf → buffer overflow.\n\n");

  // --- strncpy: con límite, pero con trampas ---
  printf("--- strncpy (parcialmente seguro) ---\n");
  strncpy(destino, "Texto largo que no cabe aqui", sizeof(destino) - 1);
  destino[sizeof(destino) - 1] = '\0';  // HAY QUE PONER \0 MANUALMENTE
  printf("  strncpy + \\0 manual: \"%s\"\n", destino);
  printf("  Trampa: strncpy NO pone \\0 si src >= n.\n\n");

  // --- snprintf: LA MEJOR OPCION ---
  printf("--- snprintf (SEGURO, recomendado) ---\n");
  snprintf(destino, sizeof(destino), "%s", "Texto largo que no cabe aqui");
  printf("  snprintf: \"%s\"\n", destino);
  printf("  SIEMPRE pone \\0. SIEMPRE respeta el tamano.\n\n");

  // --- strcat: NO verifica espacio ---
  printf("--- strcat (INSEGURO) ---\n");
  printf("  strcat(buf, src) concatena sin verificar espacio.\n");
  printf("  Si strlen(buf) + strlen(src) >= sizeof(buf) → overflow.\n\n");

  // --- strncat: con límite ---
  printf("--- strncat (parcialmente seguro) ---\n");
  char acumulador[20] = "Hola";
  size_t espacio = sizeof(acumulador) - strlen(acumulador) - 1;
  strncat(acumulador, " mundo cruel infinito", espacio);
  printf("  strncat: \"%s\"\n\n", acumulador);

  // --- sprintf: NO verifica tamaño ---
  printf("--- sprintf (INSEGURO) ---\n");
  printf("  sprintf(buf, fmt, ...) formatea sin limite.\n");
  printf("  Usar snprintf(buf, sizeof(buf), fmt, ...) SIEMPRE.\n\n");

  // Tabla resumen
  printf("=== Tabla de reemplazo ===\n");
  printf("  INSEGURA          →  SEGURA\n");
  printf("  ─────────────────────────────\n");
  printf("  gets(buf)         →  fgets(buf, sizeof(buf), stdin)\n");
  printf("  strcpy(d, s)      →  snprintf(d, sizeof(d), \"%%s\", s)\n");
  printf("  strcat(d, s)      →  snprintf(d+len, sizeof(d)-len, \"%%s\", s)\n");
  printf("  sprintf(d, f, ..) →  snprintf(d, sizeof(d), f, ..)\n");
  printf("  scanf(\"%%s\", buf)  →  fgets + strcspn\n");

  return 0;
}
