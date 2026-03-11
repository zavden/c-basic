#include <stdio.h>
#include <stdlib.h>
#include "shader_loader.h"

char *cargar_shader(const char *ruta, long *tamano_out) {
  FILE *fp = fopen(ruta, "rb");
  if (fp == NULL) {
    perror("cargar_shader");
    return NULL;
  }

  fseek(fp, 0, SEEK_END);
  long tamano = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  char *buffer = malloc((size_t)tamano + 1);
  if (buffer == NULL) {
    fclose(fp);
    return NULL;
  }

  size_t leido = fread(buffer, 1, (size_t)tamano, fp);
  buffer[leido] = '\0';
  fclose(fp);

  if (tamano_out) *tamano_out = tamano;
  return buffer;
}
