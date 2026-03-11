#include <stdio.h>
#include <stdlib.h>

// El patrón más importante de File I/O en C:
// fseek + ftell + malloc + fread = leer archivo completo a memoria.
// Lo usarás para cargar shaders WGSL, configuraciones, etc.

char *leer_archivo(const char *ruta, long *tamano_out) {
  // 1. Abrir
  FILE *fp = fopen(ruta, "rb");
  if (fp == NULL) {
    perror("leer_archivo: fopen");
    return NULL;
  }

  // 2. Obtener tamaño
  fseek(fp, 0, SEEK_END);
  long tamano = ftell(fp);
  if (tamano < 0) {
    perror("leer_archivo: ftell");
    fclose(fp);
    return NULL;
  }
  fseek(fp, 0, SEEK_SET);

  // 3. Reservar memoria (+1 para \0)
  char *buffer = malloc((size_t)tamano + 1);
  if (buffer == NULL) {
    fprintf(stderr, "leer_archivo: sin memoria para %ld bytes\n", tamano);
    fclose(fp);
    return NULL;
  }

  // 4. Leer todo
  size_t leido = fread(buffer, 1, (size_t)tamano, fp);
  if ((long)leido != tamano) {
    fprintf(stderr, "leer_archivo: leido %zu de %ld bytes\n", leido, tamano);
    free(buffer);
    fclose(fp);
    return NULL;
  }

  // 5. Terminar string y cerrar
  buffer[tamano] = '\0';
  fclose(fp);

  if (tamano_out != NULL) *tamano_out = tamano;
  return buffer;  // El llamante hace free
}

int main() {
  printf("=== Leer archivo completo a memoria ===\n\n");

  // Crear un archivo de prueba (simulando un shader)
  FILE *fp = fopen("/tmp/test_shader.wgsl", "w");
  if (fp == NULL) { perror("fopen"); return 1; }
  fprintf(fp, "@vertex\n");
  fprintf(fp, "fn vs_main(@builtin(vertex_index) idx: u32) -> @builtin(position) vec4f {\n");
  fprintf(fp, "  var pos = array<vec2f, 3>(\n");
  fprintf(fp, "    vec2f( 0.0,  0.5),\n");
  fprintf(fp, "    vec2f(-0.5, -0.5),\n");
  fprintf(fp, "    vec2f( 0.5, -0.5),\n");
  fprintf(fp, "  );\n");
  fprintf(fp, "  return vec4f(pos[idx], 0.0, 1.0);\n");
  fprintf(fp, "}\n\n");
  fprintf(fp, "@fragment\n");
  fprintf(fp, "fn fs_main() -> @location(0) vec4f {\n");
  fprintf(fp, "  return vec4f(1.0, 0.0, 0.0, 1.0);\n");
  fprintf(fp, "}\n");
  fclose(fp);
  printf("Archivo de prueba creado: /tmp/test_shader.wgsl\n\n");

  // Leer con nuestra función
  long tamano;
  char *contenido = leer_archivo("/tmp/test_shader.wgsl", &tamano);
  if (contenido == NULL) {
    printf("Error al leer el archivo.\n");
    return 1;
  }

  printf("--- Contenido (%ld bytes) ---\n", tamano);
  printf("%s", contenido);
  printf("--- Fin ---\n\n");

  // En WebGPU, harías algo como:
  // WGPUShaderModuleWGSLDescriptor wgslDesc = {
  //     .chain = { .sType = WGPUSType_ShaderModuleWGSLDescriptor },
  //     .code = contenido,
  // };
  printf("En WebGPU:\n");
  printf("  WGPUShaderModuleWGSLDescriptor desc = { .code = contenido };\n");

  free(contenido);  // El llamante es responsable de hacer free
  printf("\nMemoria liberada.\n");

  // Leer nuestro propio código fuente
  printf("\n--- Leer nuestro propio .c ---\n");
  contenido = leer_archivo("09_leer_archivo_completo.c", &tamano);
  if (contenido != NULL) {
    printf("  Nuestro codigo: %ld bytes, primeros 50 chars:\n  \"", tamano);
    for (int i = 0; i < 50 && contenido[i] != '\0'; i++) {
      putchar(contenido[i]);
    }
    printf("...\"\n");
    free(contenido);
  } else {
    printf("  (ejecuta desde el directorio del archivo)\n");
  }

  // Error: archivo inexistente
  printf("\n--- Archivo inexistente ---\n");
  contenido = leer_archivo("/no/existe.txt", NULL);
  printf("  Retorno: %p (NULL, sin crash)\n", (void *)contenido);

  return 0;
}
