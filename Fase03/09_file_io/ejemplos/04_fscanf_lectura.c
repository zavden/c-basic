#include <stdio.h>
#include <string.h>

// fscanf: scanf pero desde un archivo.
// Útil para archivos con formato predecible.

int main() {
  printf("=== fscanf: lectura formateada ===\n\n");

  // Crear archivo con formato estructurado
  FILE *fp = fopen("/tmp/datos_fscanf.txt", "w");
  if (fp == NULL) { perror("fopen w"); return 1; }
  fprintf(fp, "Ana 22 9.15\n");
  fprintf(fp, "Pedro 25 8.50\n");
  fprintf(fp, "Maria 21 9.80\n");
  fclose(fp);

  // 1. fscanf básico
  printf("--- 1. fscanf basico ---\n");
  fp = fopen("/tmp/datos_fscanf.txt", "r");
  if (fp == NULL) { perror("fopen r"); return 1; }

  char nombre[50];
  int edad;
  float promedio;

  // fscanf retorna el número de campos leídos exitosamente
  int campos;
  while ((campos = fscanf(fp, "%49s %d %f", nombre, &edad, &promedio)) == 3) {
    printf("  %s, %d anos, promedio %.2f\n", nombre, edad, promedio);
  }
  printf("  Ultima lectura: %d campos (EOF o error)\n\n", campos);
  fclose(fp);

  // 2. Problema: fscanf con nombres que tienen espacios
  printf("--- 2. Problema con espacios ---\n");
  fp = fopen("/tmp/datos_espacios.txt", "w");
  if (fp == NULL) return 1;
  fprintf(fp, "Ana Garcia 22 9.15\n");
  fprintf(fp, "Pedro Lopez 25 8.50\n");
  fclose(fp);

  fp = fopen("/tmp/datos_espacios.txt", "r");
  if (fp == NULL) return 1;

  // fscanf("%s") para en el primer espacio
  while (fscanf(fp, "%49s %d %f", nombre, &edad, &promedio) == 3) {
    printf("  nombre=\"%s\", edad=%d, promedio=%.2f\n", nombre, edad, promedio);
  }
  printf("  %%s no puede leer \"Ana Garcia\" como un solo campo!\n\n");
  fclose(fp);

  // 3. Solución: fgets + sscanf
  printf("--- 3. Solucion: fgets + sscanf ---\n");
  fp = fopen("/tmp/datos_csv.txt", "w");
  if (fp == NULL) return 1;
  fprintf(fp, "Ana Garcia,22,9.15\n");
  fprintf(fp, "Pedro Lopez,25,8.50\n");
  fprintf(fp, "Maria Ruiz,21,9.80\n");
  fclose(fp);

  fp = fopen("/tmp/datos_csv.txt", "r");
  if (fp == NULL) return 1;

  char linea[256];
  while (fgets(linea, sizeof(linea), fp) != NULL) {
    linea[strcspn(linea, "\n")] = '\0';

    // Buscar las comas
    char *primera_coma = strchr(linea, ',');
    if (primera_coma == NULL) continue;

    // Extraer nombre (antes de la primera coma)
    *primera_coma = '\0';
    snprintf(nombre, sizeof(nombre), "%s", linea);

    // Parsear edad y promedio después de la primera coma
    if (sscanf(primera_coma + 1, "%d,%f", &edad, &promedio) == 2) {
      printf("  nombre=\"%s\", edad=%d, promedio=%.2f\n",
             nombre, edad, promedio);
    }
  }
  fclose(fp);

  // 4. Contar palabras con fscanf
  printf("\n--- 4. Contar palabras ---\n");
  fp = fopen("/tmp/texto_palabras.txt", "w");
  if (fp == NULL) return 1;
  fprintf(fp, "Hola mundo esto es una prueba de contar palabras\n");
  fclose(fp);

  fp = fopen("/tmp/texto_palabras.txt", "r");
  if (fp == NULL) return 1;

  char palabra[100];
  int count = 0;
  while (fscanf(fp, "%99s", palabra) == 1) {
    count++;
  }
  printf("  Total palabras: %d\n", count);
  fclose(fp);

  printf("\n=== Recomendacion ===\n");
  printf("  fscanf: OK para formatos simples sin espacios.\n");
  printf("  fgets + sscanf: mejor para datos complejos y CSVs.\n");

  return 0;
}
