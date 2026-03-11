#include <stdio.h>
#include <string.h>

// Filesystem virtual de Emscripten.
//
// En Wasm no hay acceso al disco real del usuario.
// Emscripten implementa un filesystem virtual en memoria.
//
// Compilar:
//   emcc 10_file_virtual.c -o 10.html
//
// Para precargar archivos reales en el FS virtual:
//   echo "Hola desde un archivo real" > datos.txt
//   emcc 10_file_virtual.c -o 10.html --preload-file datos.txt
//
// Con gcc (nativo), crea datos.txt en el mismo directorio:
//   gcc -Wall -std=c11 10_file_virtual.c -o 10
//   echo "Hola desde un archivo real" > datos.txt
//   ./10

int main() {
  printf("=== Filesystem virtual en Wasm ===\n\n");

  // 1. Crear un archivo en el FS virtual (funciona en Wasm y nativo)
  printf("--- Escribir archivo ---\n");
  FILE *f = fopen("temp.txt", "w");
  if (f == NULL) {
    fprintf(stderr, "Error al crear temp.txt\n");
    return 1;
  }

  fprintf(f, "Linea 1: Hola desde C\n");
  fprintf(f, "Linea 2: Esto se escribio con fopen/fprintf\n");
  fprintf(f, "Linea 3: Funciona igual en Wasm y nativo\n");
  fclose(f);
  printf("  Archivo 'temp.txt' creado.\n");

  // 2. Leer el archivo
  printf("\n--- Leer archivo ---\n");
  f = fopen("temp.txt", "r");
  if (f == NULL) {
    fprintf(stderr, "Error al leer temp.txt\n");
    return 1;
  }

  char linea[256];
  int num = 1;
  while (fgets(linea, sizeof(linea), f) != NULL) {
    // Quitar newline
    size_t len = strlen(linea);
    if (len > 0 && linea[len - 1] == '\n') linea[len - 1] = '\0';
    printf("  [%d] %s\n", num++, linea);
  }
  fclose(f);

  // 3. Intentar leer archivo precargado (solo funciona si se uso --preload-file)
  printf("\n--- Leer archivo precargado ---\n");
  f = fopen("datos.txt", "r");
  if (f != NULL) {
    while (fgets(linea, sizeof(linea), f) != NULL) {
      size_t len = strlen(linea);
      if (len > 0 && linea[len - 1] == '\n') linea[len - 1] = '\0';
      printf("  %s\n", linea);
    }
    fclose(f);
  } else {
    printf("  'datos.txt' no encontrado.\n");
    printf("  Para precargar: emcc ... --preload-file datos.txt\n");
  }

  // 4. En Wasm, temp.txt existe solo en memoria (se pierde al cerrar la pagina)
  printf("\n--- Nota ---\n");
  printf("En Wasm, los archivos creados con fopen viven en memoria.\n");
  printf("Se pierden al cerrar la pagina del navegador.\n");
  printf("Para persistencia, usar localStorage via JavaScript.\n");

  return 0;
}
