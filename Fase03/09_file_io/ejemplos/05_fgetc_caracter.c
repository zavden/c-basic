#include <stdio.h>

// fgetc: leer carácter por carácter.
// Retorna int (no char) para poder representar EOF.

int main() {
  printf("=== fgetc: lectura caracter a caracter ===\n\n");

  // Crear archivo de prueba
  FILE *fp = fopen("/tmp/test_fgetc.txt", "w");
  if (fp == NULL) { perror("fopen"); return 1; }
  fprintf(fp, "Hola\nMundo\n123\n");
  fclose(fp);

  // 1. Leer carácter por carácter
  printf("--- 1. fgetc basico ---\n");
  fp = fopen("/tmp/test_fgetc.txt", "r");
  if (fp == NULL) { perror("fopen"); return 1; }

  int c;  // int, NO char (para poder comparar con EOF)
  printf("  Caracteres: ");
  while ((c = fgetc(fp)) != EOF) {
    if (c == '\n') {
      printf("[\\n]");
    } else {
      printf("%c", c);
    }
  }
  printf("\n\n");
  fclose(fp);

  // 2. Contar caracteres, líneas y palabras (mini wc)
  printf("--- 2. Mini wc ---\n");
  fp = fopen("/tmp/test_fgetc.txt", "r");
  if (fp == NULL) return 1;

  int chars = 0, lineas = 0, palabras = 0;
  int en_palabra = 0;

  while ((c = fgetc(fp)) != EOF) {
    chars++;
    if (c == '\n') lineas++;

    if (c == ' ' || c == '\n' || c == '\t') {
      en_palabra = 0;
    } else if (!en_palabra) {
      en_palabra = 1;
      palabras++;
    }
  }
  printf("  %d lineas, %d palabras, %d caracteres\n\n", lineas, palabras, chars);
  fclose(fp);

  // 3. Copiar archivo carácter por carácter
  printf("--- 3. Copiar archivo ---\n");
  FILE *src = fopen("/tmp/test_fgetc.txt", "r");
  FILE *dst = fopen("/tmp/test_copia.txt", "w");
  if (src == NULL || dst == NULL) {
    if (src) fclose(src);
    if (dst) fclose(dst);
    perror("fopen copia");
    return 1;
  }

  int copiados = 0;
  while ((c = fgetc(src)) != EOF) {
    fputc(c, dst);
    copiados++;
  }
  printf("  Copiados %d caracteres a /tmp/test_copia.txt\n\n", copiados);
  fclose(src);
  fclose(dst);

  // 4. ¿Por qué int y no char?
  printf("--- 4. Por que int? ---\n");
  printf("  char tiene 256 valores posibles (0-255).\n");
  printf("  EOF es tipicamente -1.\n");
  printf("  Si usas char, un byte 0xFF (255) seria -1 como signed char.\n");
  printf("  Confundirias un byte valido con EOF.\n");
  printf("  Con int: EOF = -1, bytes validos = 0-255. Sin ambiguedad.\n");

  // 5. ungetc: devolver un carácter al stream
  printf("\n--- 5. ungetc ---\n");
  fp = fopen("/tmp/test_fgetc.txt", "r");
  if (fp == NULL) return 1;

  c = fgetc(fp);
  printf("  Primer caracter: '%c'\n", c);
  ungetc(c, fp);  // Lo devolvemos al stream
  c = fgetc(fp);  // Lo leemos de nuevo
  printf("  Despues de ungetc: '%c' (el mismo)\n", c);
  fclose(fp);

  return 0;
}
