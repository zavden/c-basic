#include <stdio.h>
#include <string.h>

// Demostrar los distintos modos de apertura y sus efectos.

void mostrar_contenido(const char *ruta, const char *label) {
  FILE *fp = fopen(ruta, "r");
  if (fp == NULL) {
    printf("  [%s] Archivo no existe.\n", label);
    return;
  }
  printf("  [%s] Contenido:\n", label);
  char linea[256];
  int n = 0;
  while (fgets(linea, sizeof(linea), fp) != NULL) {
    printf("    %s", linea);
    n++;
  }
  if (n == 0) printf("    (vacio)\n");
  fclose(fp);
}

int main() {
  printf("=== Modos de apertura ===\n\n");
  const char *ruta = "/tmp/test_modos.txt";

  // 1. "w" - Crear y escribir (trunca si existe)
  printf("--- 1. Modo \"w\" (escribir, trunca) ---\n");
  FILE *fp = fopen(ruta, "w");
  if (fp == NULL) { perror("fopen"); return 1; }
  fprintf(fp, "Linea original 1\n");
  fprintf(fp, "Linea original 2\n");
  fclose(fp);
  mostrar_contenido(ruta, "despues de w");

  // Escribir de nuevo con "w" → TRUNCA
  printf("\n  Abrir de nuevo con \"w\"...\n");
  fp = fopen(ruta, "w");
  fprintf(fp, "Nueva linea unica\n");
  fclose(fp);
  mostrar_contenido(ruta, "despues de 2do w");
  printf("  -> El contenido anterior se perdio!\n\n");

  // 2. "a" - Append (no trunca)
  printf("--- 2. Modo \"a\" (append) ---\n");
  fp = fopen(ruta, "a");
  if (fp == NULL) return 1;
  fprintf(fp, "Linea append 1\n");
  fprintf(fp, "Linea append 2\n");
  fclose(fp);
  mostrar_contenido(ruta, "despues de a");
  printf("  -> El contenido anterior se preservo.\n\n");

  // 3. "r" - Solo lectura
  printf("--- 3. Modo \"r\" (lectura) ---\n");
  fp = fopen(ruta, "r");
  if (fp == NULL) return 1;
  // fprintf(fp, "Intentar escribir\n");  // Error: solo lectura
  printf("  Solo se puede leer. No se puede escribir.\n");
  fclose(fp);

  // "r" con archivo inexistente
  fp = fopen("/tmp/no_existe_xyz.txt", "r");
  printf("  fopen(inexistente, \"r\") = %p (NULL = error)\n\n",
         (void *)fp);

  // 4. "r+" - Lectura y escritura
  printf("--- 4. Modo \"r+\" (lectura + escritura) ---\n");
  fp = fopen(ruta, "r+");
  if (fp == NULL) return 1;

  char linea[256];
  fgets(linea, sizeof(linea), fp);
  linea[strcspn(linea, "\n")] = '\0';
  printf("  Leido: \"%s\"\n", linea);

  // Escribir al final
  fseek(fp, 0, SEEK_END);
  fprintf(fp, "Escrito con r+\n");
  fclose(fp);
  mostrar_contenido(ruta, "despues de r+");

  // 5. "w+" vs "a+"
  printf("\n--- 5. Comparacion ---\n");
  printf("  \"w\"  = Escritura. Trunca. No lee.\n");
  printf("  \"a\"  = Append. No trunca. No lee.\n");
  printf("  \"r\"  = Lectura. No escribe. Error si no existe.\n");
  printf("  \"r+\" = Lectura+escritura. No trunca. Error si no existe.\n");
  printf("  \"w+\" = Lectura+escritura. TRUNCA. Crea si no existe.\n");
  printf("  \"a+\" = Lectura+append. No trunca. Crea si no existe.\n");
  printf("\n  Agregar 'b' para modo binario: \"rb\", \"wb\", etc.\n");

  return 0;
}
