#include <stdio.h>
#include <stdlib.h>
#include "shader_loader.h"

char *cargar_shader(const char *ruta, long *tamano) {
  FILE *fp = fopen(ruta, "rb");
  if (fp == NULL) {
    fprintf(stderr, "[Shader] Error al abrir: %s\n", ruta);
    return NULL;
  }
  fseek(fp, 0, SEEK_END);
  long tam = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  char *buf = malloc((size_t)tam + 1);
  if (buf == NULL) { fclose(fp); return NULL; }

  fread(buf, 1, (size_t)tam, fp);
  buf[tam] = '\0';
  fclose(fp);

  if (tamano) *tamano = tam;
  printf("[Shader] Cargado: %s (%ld bytes)\n", ruta, tam);
  return buf;
}
