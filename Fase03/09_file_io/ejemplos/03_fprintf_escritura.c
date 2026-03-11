#include <stdio.h>

// fprintf: printf pero a un archivo.
// Idéntico formato, idénticos especificadores.

typedef struct {
  char nombre[30];
  int edad;
  float promedio;
} Estudiante;

int main() {
  printf("=== fprintf: escritura formateada ===\n\n");

  Estudiante grupo[] = {
    {"Ana Garcia", 22, 9.15f},
    {"Pedro Lopez", 25, 8.50f},
    {"Maria Ruiz", 21, 9.80f},
    {"Carlos Diaz", 23, 7.90f},
  };
  int n = sizeof(grupo) / sizeof(grupo[0]);

  // 1. Escribir un reporte a archivo
  printf("--- 1. Escribir reporte ---\n");
  FILE *fp = fopen("/tmp/reporte.txt", "w");
  if (fp == NULL) { perror("fopen"); return 1; }

  fprintf(fp, "========== REPORTE DE ESTUDIANTES ==========\n");
  fprintf(fp, "%-20s %5s %10s\n", "Nombre", "Edad", "Promedio");
  fprintf(fp, "%-20s %5s %10s\n", "--------------------", "-----", "----------");

  for (int i = 0; i < n; i++) {
    fprintf(fp, "%-20s %5d %10.2f\n",
            grupo[i].nombre, grupo[i].edad, grupo[i].promedio);
  }

  fprintf(fp, "=============================================\n");
  fprintf(fp, "Total estudiantes: %d\n", n);

  fclose(fp);
  printf("  Reporte escrito en /tmp/reporte.txt\n");

  // 2. Verificar: leer e imprimir
  printf("\n--- 2. Contenido del reporte ---\n");
  fp = fopen("/tmp/reporte.txt", "r");
  if (fp == NULL) { perror("fopen r"); return 1; }

  char linea[256];
  while (fgets(linea, sizeof(linea), fp) != NULL) {
    printf("  %s", linea);
  }
  fclose(fp);

  // 3. Escribir CSV
  printf("\n--- 3. Escribir CSV ---\n");
  fp = fopen("/tmp/estudiantes.csv", "w");
  if (fp == NULL) { perror("fopen csv"); return 1; }

  fprintf(fp, "nombre,edad,promedio\n");  // Header
  for (int i = 0; i < n; i++) {
    fprintf(fp, "%s,%d,%.2f\n",
            grupo[i].nombre, grupo[i].edad, grupo[i].promedio);
  }
  fclose(fp);
  printf("  CSV escrito en /tmp/estudiantes.csv\n");

  // Verificar
  fp = fopen("/tmp/estudiantes.csv", "r");
  if (fp != NULL) {
    while (fgets(linea, sizeof(linea), fp) != NULL) {
      printf("  %s", linea);
    }
    fclose(fp);
  }

  // 4. fputs y fputc
  printf("\n--- 4. fputs y fputc ---\n");
  fp = fopen("/tmp/test_fputs.txt", "w");
  if (fp == NULL) { perror("fopen fputs"); return 1; }

  fputs("Linea con fputs\n", fp);     // No añade \n automáticamente
  fputs("Otra linea\n", fp);
  fputc('A', fp);                      // Un solo carácter
  fputc('\n', fp);

  fclose(fp);

  fp = fopen("/tmp/test_fputs.txt", "r");
  if (fp != NULL) {
    while (fgets(linea, sizeof(linea), fp) != NULL) {
      printf("  %s", linea);
    }
    fclose(fp);
  }

  return 0;
}
