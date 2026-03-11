#include <stdio.h>
#include <stdlib.h>

// Copiar un archivo: dos estrategias (byte a byte vs bloques).

long obtener_tamano(FILE *fp) {
  long pos = ftell(fp);  // Guardar posición actual
  fseek(fp, 0, SEEK_END);
  long tam = ftell(fp);
  fseek(fp, pos, SEEK_SET);  // Restaurar posición
  return tam;
}

// Método 1: byte a byte con fgetc/fputc (lento pero simple)
int copiar_byte_a_byte(const char *src, const char *dst) {
  FILE *fin = fopen(src, "rb");
  if (fin == NULL) { perror("fopen src"); return -1; }

  FILE *fout = fopen(dst, "wb");
  if (fout == NULL) {
    perror("fopen dst");
    fclose(fin);
    return -1;
  }

  int c;
  long count = 0;
  while ((c = fgetc(fin)) != EOF) {
    fputc(c, fout);
    count++;
  }

  fclose(fout);
  fclose(fin);
  return (int)count;
}

// Método 2: por bloques con fread/fwrite (rápido)
int copiar_por_bloques(const char *src, const char *dst) {
  FILE *fin = fopen(src, "rb");
  if (fin == NULL) { perror("fopen src"); return -1; }

  FILE *fout = fopen(dst, "wb");
  if (fout == NULL) {
    perror("fopen dst");
    fclose(fin);
    return -1;
  }

  char buffer[4096];  // 4KB por bloque
  size_t leido;
  long total = 0;

  while ((leido = fread(buffer, 1, sizeof(buffer), fin)) > 0) {
    size_t escrito = fwrite(buffer, 1, leido, fout);
    if (escrito != leido) {
      perror("fwrite");
      fclose(fin);
      fclose(fout);
      return -1;
    }
    total += (long)leido;
  }

  fclose(fout);
  fclose(fin);
  return (int)total;
}

int main() {
  printf("=== Copiar archivos ===\n\n");

  // Crear archivo de prueba
  const char *original = "/tmp/original.txt";
  FILE *fp = fopen(original, "w");
  if (fp == NULL) { perror("fopen"); return 1; }
  for (int i = 0; i < 100; i++) {
    fprintf(fp, "Linea %03d: contenido de prueba para copiar archivos.\n", i + 1);
  }
  fclose(fp);

  // Tamaño
  fp = fopen(original, "rb");
  if (fp == NULL) return 1;
  long tam = obtener_tamano(fp);
  fclose(fp);
  printf("Archivo original: %ld bytes\n\n", tam);

  // Método 1: byte a byte
  printf("--- Metodo 1: byte a byte ---\n");
  int bytes1 = copiar_byte_a_byte(original, "/tmp/copia_bytes.txt");
  printf("  Copiados: %d bytes\n", bytes1);

  // Método 2: por bloques
  printf("\n--- Metodo 2: bloques de 4KB ---\n");
  int bytes2 = copiar_por_bloques(original, "/tmp/copia_bloques.txt");
  printf("  Copiados: %d bytes\n", bytes2);

  // Verificar que son iguales
  printf("\n--- Verificar ---\n");
  FILE *f1 = fopen("/tmp/copia_bytes.txt", "rb");
  FILE *f2 = fopen("/tmp/copia_bloques.txt", "rb");
  if (f1 == NULL || f2 == NULL) {
    if (f1) fclose(f1);
    if (f2) fclose(f2);
    return 1;
  }

  int iguales = 1;
  int c1, c2;
  while (1) {
    c1 = fgetc(f1);
    c2 = fgetc(f2);
    if (c1 != c2) { iguales = 0; break; }
    if (c1 == EOF) break;
  }
  printf("  Las copias son %s\n", iguales ? "IDENTICAS" : "DIFERENTES");
  fclose(f1);
  fclose(f2);

  printf("\n=== Comparacion ===\n");
  printf("  Byte a byte:  simple, lento (1 syscall por byte).\n");
  printf("  Por bloques:  rapido (1 syscall por 4KB).\n");
  printf("  Siempre usar bloques para archivos grandes.\n");

  return 0;
}
