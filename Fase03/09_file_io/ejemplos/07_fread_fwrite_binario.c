#include <stdio.h>
#include <string.h>

// fread y fwrite: leer/escribir datos binarios crudos.
// Ideal para structs, arrays numéricos, y datos no textuales.

typedef struct {
  char nombre[30];
  int edad;
  float promedio;
} Estudiante;

int main() {
  printf("=== fread y fwrite: archivos binarios ===\n\n");

  Estudiante grupo[] = {
    {"Ana Garcia", 22, 9.15f},
    {"Pedro Lopez", 25, 8.50f},
    {"Maria Ruiz", 21, 9.80f},
  };
  int n = sizeof(grupo) / sizeof(grupo[0]);

  // 1. Escribir structs en binario
  printf("--- 1. Escribir structs en binario ---\n");
  FILE *fp = fopen("/tmp/estudiantes.bin", "wb");
  if (fp == NULL) { perror("fopen wb"); return 1; }

  size_t escritos = fwrite(grupo, sizeof(Estudiante), n, fp);
  printf("  Escritos: %zu structs de %zu bytes cada uno\n",
         escritos, sizeof(Estudiante));
  printf("  Total: %zu bytes\n", escritos * sizeof(Estudiante));
  fclose(fp);

  // 2. Leer structs de vuelta
  printf("\n--- 2. Leer structs de binario ---\n");
  Estudiante leidos[3];
  fp = fopen("/tmp/estudiantes.bin", "rb");
  if (fp == NULL) { perror("fopen rb"); return 1; }

  size_t n_leidos = fread(leidos, sizeof(Estudiante), 3, fp);
  printf("  Leidos: %zu structs\n", n_leidos);

  for (size_t i = 0; i < n_leidos; i++) {
    printf("  [%zu] %s, %d, %.2f\n", i,
           leidos[i].nombre, leidos[i].edad, leidos[i].promedio);
  }
  fclose(fp);

  // 3. Escribir array de enteros
  printf("\n--- 3. Array de enteros en binario ---\n");
  int numeros[] = {100, 200, 300, 400, 500};
  fp = fopen("/tmp/numeros.bin", "wb");
  if (fp == NULL) return 1;
  fwrite(numeros, sizeof(int), 5, fp);
  fclose(fp);

  // Leer de vuelta
  int numeros_leidos[5] = {0};
  fp = fopen("/tmp/numeros.bin", "rb");
  if (fp == NULL) return 1;
  fread(numeros_leidos, sizeof(int), 5, fp);
  fclose(fp);

  printf("  Leidos: ");
  for (int i = 0; i < 5; i++) printf("%d ", numeros_leidos[i]);
  printf("\n");

  // 4. Verificar fread parcial
  printf("\n--- 4. Lectura parcial ---\n");
  fp = fopen("/tmp/numeros.bin", "rb");
  if (fp == NULL) return 1;

  int buf[10];  // Pedimos 10, pero solo hay 5
  size_t leidos_n = fread(buf, sizeof(int), 10, fp);
  printf("  Pedimos 10, leimos %zu (el archivo solo tiene 5)\n", leidos_n);

  if (feof(fp)) printf("  feof = true (llegamos al final)\n");
  fclose(fp);

  // 5. Texto vs binario
  printf("\n--- 5. Texto vs binario (tamaño) ---\n");

  // Como texto
  fp = fopen("/tmp/numeros_texto.txt", "w");
  if (fp == NULL) return 1;
  for (int i = 0; i < 5; i++) fprintf(fp, "%d\n", numeros[i]);
  fclose(fp);

  // Comparar tamaños
  fp = fopen("/tmp/numeros_texto.txt", "rb");
  if (fp != NULL) {
    fseek(fp, 0, SEEK_END);
    printf("  numeros_texto.txt: %ld bytes (texto legible)\n", ftell(fp));
    fclose(fp);
  }

  fp = fopen("/tmp/numeros.bin", "rb");
  if (fp != NULL) {
    fseek(fp, 0, SEEK_END);
    printf("  numeros.bin:       %ld bytes (binario compacto)\n", ftell(fp));
    fclose(fp);
  }

  printf("\n  Binario: mas compacto, mas rapido, no legible.\n");
  printf("  Texto:   legible, portable, mas grande.\n");

  return 0;
}
