#include <stdio.h>

// Abrir y cerrar archivos: el ciclo básico de File I/O en C.

int main() {
  printf("=== fopen y fclose ===\n\n");

  // 1. Abrir para lectura (el archivo debe existir)
  printf("--- 1. Abrir para lectura ---\n");
  FILE *fp = fopen("01_fopen_fclose.c", "r");  // Leemos nuestro propio código
  if (fp == NULL) {
    perror("fopen lectura");
    return 1;
  }
  printf("  Archivo abierto correctamente: %p\n", (void *)fp);

  // Leer las primeras 3 líneas
  char linea[256];
  for (int i = 0; i < 3 && fgets(linea, sizeof(linea), fp) != NULL; i++) {
    printf("  Linea %d: %s", i + 1, linea);
  }

  fclose(fp);
  fp = NULL;
  printf("  Archivo cerrado.\n\n");

  // 2. Abrir para escritura (crea nuevo o trunca)
  printf("--- 2. Abrir para escritura ---\n");
  fp = fopen("/tmp/test_fopen.txt", "w");
  if (fp == NULL) {
    perror("fopen escritura");
    return 1;
  }
  fprintf(fp, "Linea 1: Hola archivo\n");
  fprintf(fp, "Linea 2: Datos de prueba\n");
  fprintf(fp, "Linea 3: Numero %d, Float %.2f\n", 42, 3.14);
  fclose(fp);
  printf("  Escrito /tmp/test_fopen.txt\n\n");

  // 3. Leer lo que acabamos de escribir
  printf("--- 3. Leer lo escrito ---\n");
  fp = fopen("/tmp/test_fopen.txt", "r");
  if (fp == NULL) {
    perror("fopen re-lectura");
    return 1;
  }
  while (fgets(linea, sizeof(linea), fp) != NULL) {
    printf("  %s", linea);
  }
  fclose(fp);
  printf("\n");

  // 4. Abrir para append (añadir al final)
  printf("--- 4. Append ---\n");
  fp = fopen("/tmp/test_fopen.txt", "a");
  if (fp == NULL) {
    perror("fopen append");
    return 1;
  }
  fprintf(fp, "Linea 4: Añadida con append\n");
  fclose(fp);

  // Verificar
  fp = fopen("/tmp/test_fopen.txt", "r");
  if (fp != NULL) {
    int count = 0;
    while (fgets(linea, sizeof(linea), fp) != NULL) count++;
    printf("  Ahora el archivo tiene %d lineas.\n\n", count);
    fclose(fp);
  }

  // 5. Error: archivo que no existe
  printf("--- 5. Archivo inexistente ---\n");
  fp = fopen("/no/existe/archivo.txt", "r");
  if (fp == NULL) {
    perror("  fopen inexistente");
    printf("  fp es NULL. Sin crash.\n\n");
  }

  // 6. Los 3 archivos estándar
  printf("--- 6. Archivos estandar ---\n");
  printf("  stdout = %p\n", (void *)stdout);
  printf("  stderr = %p\n", (void *)stderr);
  printf("  stdin  = %p\n", (void *)stdin);
  fprintf(stdout, "  fprintf a stdout = printf normal\n");
  fprintf(stderr, "  fprintf a stderr = mensaje de error\n");

  return 0;
}
