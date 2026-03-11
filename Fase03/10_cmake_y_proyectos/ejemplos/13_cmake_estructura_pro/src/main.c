#include <stdio.h>
#include "renderer.h"
#include "shader_loader.h"

int main() {
  printf("=== %s v%s ===\n\n", PROJECT_NAME, PROJECT_VERSION);

  // Cargar shader
  long tam;
  char *shader = cargar_shader("assets/ejemplo.wgsl", &tam);
  if (shader == NULL) {
    fprintf(stderr, "Error al cargar shader\n");
    return 1;
  }
  printf("Shader cargado: %ld bytes\n\n", tam);

  // Inicializar renderer
  Renderer r;
  renderer_init(&r, 800, 600);
  renderer_info(&r);

  // Simular un frame
  renderer_begin_frame(&r);
  printf("  (Aqui iria el renderizado con el shader cargado)\n");
  renderer_end_frame(&r);

  // Limpiar
  free(shader);
  renderer_destroy(&r);

  return 0;
}
