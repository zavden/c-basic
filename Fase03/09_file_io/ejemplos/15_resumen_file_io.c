#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Resumen completo de File I/O en C.
// Una función helper reutilizable + tabla de referencia.

// === Función reutilizable: leer archivo completo ===
char *leer_archivo(const char *ruta, long *tam_out) {
  FILE *fp = fopen(ruta, "rb");
  if (fp == NULL) return NULL;

  fseek(fp, 0, SEEK_END);
  long tam = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  char *buf = malloc((size_t)tam + 1);
  if (buf == NULL) { fclose(fp); return NULL; }

  size_t leido = fread(buf, 1, (size_t)tam, fp);
  buf[leido] = '\0';
  fclose(fp);

  if (tam_out) *tam_out = tam;
  return buf;
}

// === Función reutilizable: escribir string a archivo ===
int escribir_archivo(const char *ruta, const char *contenido) {
  FILE *fp = fopen(ruta, "w");
  if (fp == NULL) return -1;
  fputs(contenido, fp);
  fclose(fp);
  return 0;
}

// === Función reutilizable: contar líneas ===
int contar_lineas(const char *ruta) {
  FILE *fp = fopen(ruta, "r");
  if (fp == NULL) return -1;

  int lineas = 0;
  int c;
  while ((c = fgetc(fp)) != EOF) {
    if (c == '\n') lineas++;
  }
  fclose(fp);
  return lineas;
}

int main() {
  printf("============================================\n");
  printf("   RESUMEN DE FILE I/O EN C\n");
  printf("============================================\n\n");

  // Crear archivo de prueba
  const char *ruta = "/tmp/resumen_test.txt";
  escribir_archivo(ruta,
    "Linea 1: Hola mundo\n"
    "Linea 2: File I/O en C\n"
    "Linea 3: fopen, fread, fwrite, fclose\n"
    "Linea 4: stdin, stdout, stderr\n"
    "Linea 5: Fin del resumen\n"
  );

  // Leer completo
  long tam;
  char *contenido = leer_archivo(ruta, &tam);
  if (contenido != NULL) {
    printf("--- Archivo leido (%ld bytes, %d lineas) ---\n",
           tam, contar_lineas(ruta));
    printf("%s\n", contenido);
    free(contenido);
  }

  // Tabla de funciones
  printf("=== FUNCIONES DE LECTURA ===\n");
  printf("  %-30s %s\n", "fgets(buf, n, fp)", "Leer linea (segura, con limite)");
  printf("  %-30s %s\n", "fgetc(fp)", "Leer un caracter (retorna int)");
  printf("  %-30s %s\n", "fscanf(fp, fmt, ...)", "Leer con formato");
  printf("  %-30s %s\n", "fread(buf, sz, n, fp)", "Leer n bloques binarios");

  printf("\n=== FUNCIONES DE ESCRITURA ===\n");
  printf("  %-30s %s\n", "fprintf(fp, fmt, ...)", "Escribir con formato");
  printf("  %-30s %s\n", "fputs(str, fp)", "Escribir string (sin \\n auto)");
  printf("  %-30s %s\n", "fputc(c, fp)", "Escribir un caracter");
  printf("  %-30s %s\n", "fwrite(buf, sz, n, fp)", "Escribir n bloques binarios");

  printf("\n=== FUNCIONES DE CONTROL ===\n");
  printf("  %-30s %s\n", "fopen(ruta, modo)", "Abrir archivo (retorna FILE*)");
  printf("  %-30s %s\n", "fclose(fp)", "Cerrar archivo (flush + liberar)");
  printf("  %-30s %s\n", "fseek(fp, offset, origen)", "Mover cursor");
  printf("  %-30s %s\n", "ftell(fp)", "Posicion actual");
  printf("  %-30s %s\n", "rewind(fp)", "Volver al inicio");
  printf("  %-30s %s\n", "fflush(fp)", "Forzar escritura al disco");
  printf("  %-30s %s\n", "feof(fp)", "True si se llego al final");
  printf("  %-30s %s\n", "ferror(fp)", "True si hubo error");

  printf("\n=== MODOS DE APERTURA ===\n");
  printf("  \"r\"  = Lectura texto.       \"rb\"  = Lectura binario.\n");
  printf("  \"w\"  = Escritura (TRUNCA).   \"wb\"  = Escritura binario.\n");
  printf("  \"a\"  = Append.              \"ab\"  = Append binario.\n");
  printf("  \"r+\" = Leer+escribir.        \"r+b\" = L+E binario.\n");
  printf("  \"w+\" = L+E (TRUNCA).         \"a+\"  = L+append.\n");

  printf("\n=== PATRON: LEER ARCHIVO COMPLETO ===\n");
  printf("  fopen → fseek(END) → ftell → fseek(SET) → malloc → fread → fclose\n");

  printf("\n=== CHECKLIST ===\n");
  printf("  [x] Verificar fopen != NULL\n");
  printf("  [x] Verificar fread/fwrite retorno\n");
  printf("  [x] Cerrar con fclose SIEMPRE\n");
  printf("  [x] Usar fgets (no gets) para lectura\n");
  printf("  [x] Quitar \\n despues de fgets\n");
  printf("  [x] fgetc retorna int (no char)\n");
  printf("  [x] perror() para errores informativos\n");
  printf("  [x] free() el buffer de leer_archivo()\n");

  return 0;
}
