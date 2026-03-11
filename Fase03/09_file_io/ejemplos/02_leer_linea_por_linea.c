#include <stdio.h>
#include <string.h>

// fgets: la forma segura de leer línea por línea.
// Lee hasta n-1 chars o hasta \n (lo que ocurra primero).

int main() {
  printf("=== Leer linea por linea con fgets ===\n\n");

  // Crear un archivo de prueba
  FILE *fp = fopen("/tmp/test_lineas.txt", "w");
  if (fp == NULL) { perror("fopen w"); return 1; }

  fprintf(fp, "Primera linea\n");
  fprintf(fp, "Segunda linea con mas texto\n");
  fprintf(fp, "Tercera: numeros 42 y 3.14\n");
  fprintf(fp, "Cuarta linea\n");
  fprintf(fp, "Quinta y ultima\n");
  fclose(fp);

  // Leer línea por línea
  printf("--- Lectura con fgets ---\n");
  fp = fopen("/tmp/test_lineas.txt", "r");
  if (fp == NULL) { perror("fopen r"); return 1; }

  char linea[256];
  int num = 0;

  while (fgets(linea, sizeof(linea), fp) != NULL) {
    num++;
    // fgets incluye el \n, lo mostramos explícitamente
    printf("  [%d] len=%2zu \"%s\"", num, strlen(linea), linea);
    // No necesitamos \n porque la línea ya lo tiene
  }
  printf("  Total: %d lineas\n\n", num);
  fclose(fp);

  // Quitar el \n
  printf("--- Quitar el \\n ---\n");
  fp = fopen("/tmp/test_lineas.txt", "r");
  if (fp == NULL) return 1;

  while (fgets(linea, sizeof(linea), fp) != NULL) {
    // Método estándar: reemplazar \n por \0
    linea[strcspn(linea, "\n")] = '\0';
    printf("  \"%s\"\n", linea);
  }
  fclose(fp);

  // Buffer pequeño: truncamiento
  printf("\n--- Buffer pequeno (10 bytes) ---\n");
  fp = fopen("/tmp/test_lineas.txt", "r");
  if (fp == NULL) return 1;

  char buf_chico[10];
  int fragmentos = 0;
  while (fgets(buf_chico, sizeof(buf_chico), fp) != NULL) {
    fragmentos++;
    buf_chico[strcspn(buf_chico, "\n")] = '\0';
    printf("  fragmento %d: \"%s\"\n", fragmentos, buf_chico);
  }
  printf("  Con buffer de 10: %d fragmentos (las lineas se partieron)\n",
         fragmentos);
  fclose(fp);

  // fgets retorna NULL al final
  printf("\n--- Fin de archivo ---\n");
  fp = fopen("/tmp/test_lineas.txt", "r");
  if (fp == NULL) return 1;

  // Leer hasta que retorne NULL
  int lecturas = 0;
  while (fgets(linea, sizeof(linea), fp) != NULL) {
    lecturas++;
  }
  // Ahora feof es true
  printf("  fgets retorno NULL despues de %d lecturas\n", lecturas);
  printf("  feof(fp) = %d (llegamos al final)\n", feof(fp) != 0);
  fclose(fp);

  return 0;
}
