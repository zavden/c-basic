#include <stdio.h>

// fseek y ftell: moverse dentro de un archivo.
// fseek posiciona el cursor; ftell dice dónde está.

int main() {
  printf("=== fseek y ftell ===\n\n");

  // Crear archivo de prueba
  FILE *fp = fopen("/tmp/test_seek.txt", "w");
  if (fp == NULL) { perror("fopen"); return 1; }
  fprintf(fp, "ABCDEFGHIJKLMNOPQRSTUVWXYZ\n");
  fprintf(fp, "0123456789\n");
  fprintf(fp, "abcdefghij\n");
  fclose(fp);

  // Abrir para lectura
  fp = fopen("/tmp/test_seek.txt", "r");
  if (fp == NULL) return 1;

  // 1. ftell: posición actual
  printf("--- 1. ftell ---\n");
  printf("  Posicion inicial: %ld\n", ftell(fp));

  char c = fgetc(fp);
  printf("  Despues de leer '%c': posicion = %ld\n\n", c, ftell(fp));

  // 2. SEEK_SET: posición absoluta desde el inicio
  printf("--- 2. SEEK_SET (desde el inicio) ---\n");
  fseek(fp, 0, SEEK_SET);
  printf("  fseek(0, SEEK_SET): posicion = %ld\n", ftell(fp));
  c = fgetc(fp);
  printf("  Caracter: '%c' (primer byte)\n", c);

  fseek(fp, 5, SEEK_SET);
  c = fgetc(fp);
  printf("  fseek(5, SEEK_SET): caracter = '%c' (byte 5 = 'F')\n\n", c);

  // 3. SEEK_CUR: relativo a la posición actual
  printf("--- 3. SEEK_CUR (desde posicion actual) ---\n");
  fseek(fp, 0, SEEK_SET);  // Volver al inicio
  fseek(fp, 3, SEEK_CUR);  // Avanzar 3
  c = fgetc(fp);
  printf("  Inicio + 3 = '%c' (byte 3 = 'D')\n", c);

  fseek(fp, -2, SEEK_CUR);  // Retroceder 2
  c = fgetc(fp);
  printf("  Retroceder 2 = '%c' (byte 2+1 = 'C'... depende)\n\n", c);

  // 4. SEEK_END: relativo al final
  printf("--- 4. SEEK_END (desde el final) ---\n");
  fseek(fp, 0, SEEK_END);
  long tamano = ftell(fp);
  printf("  fseek(0, SEEK_END): posicion = %ld (tamano del archivo)\n", tamano);

  fseek(fp, -5, SEEK_END);
  printf("  fseek(-5, SEEK_END): posicion = %ld\n", ftell(fp));
  c = fgetc(fp);
  printf("  Caracter: '%c'\n\n", c);

  // 5. rewind: volver al inicio (equivale a fseek(fp, 0, SEEK_SET))
  printf("--- 5. rewind ---\n");
  rewind(fp);
  printf("  Despues de rewind: posicion = %ld\n", ftell(fp));

  fclose(fp);

  // 6. Patrón: obtener tamaño del archivo
  printf("\n--- 6. Patron: tamano del archivo ---\n");
  fp = fopen("/tmp/test_seek.txt", "rb");
  if (fp != NULL) {
    fseek(fp, 0, SEEK_END);
    long tam = ftell(fp);
    fseek(fp, 0, SEEK_SET);  // Volver al inicio para poder leer
    printf("  Tamano: %ld bytes\n", tam);
    fclose(fp);
  }

  // 7. Acceso aleatorio en archivo binario
  printf("\n--- 7. Acceso aleatorio binario ---\n");
  fp = fopen("/tmp/acceso_aleatorio.bin", "wb");
  if (fp == NULL) return 1;
  int datos[] = {10, 20, 30, 40, 50};
  fwrite(datos, sizeof(int), 5, fp);
  fclose(fp);

  fp = fopen("/tmp/acceso_aleatorio.bin", "rb");
  if (fp == NULL) return 1;

  // Leer el tercer elemento directamente (indice 2)
  fseek(fp, 2 * sizeof(int), SEEK_SET);
  int valor;
  fread(&valor, sizeof(int), 1, fp);
  printf("  datos[2] leido directamente: %d\n", valor);

  // Leer el último
  fseek(fp, -1 * (long)sizeof(int), SEEK_END);
  fread(&valor, sizeof(int), 1, fp);
  printf("  Ultimo elemento: %d\n", valor);

  fclose(fp);

  return 0;
}
