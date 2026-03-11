#include <stdio.h>
#include <stdlib.h>
#include "file_utils.h"

char *leer_archivo(const char *ruta, long *tamano) {
  FILE *fp = fopen(ruta, "rb");
  if (fp == NULL) return NULL;
  fseek(fp, 0, SEEK_END);
  long tam = ftell(fp);
  fseek(fp, 0, SEEK_SET);
  char *buf = malloc((size_t)tam + 1);
  if (buf == NULL) { fclose(fp); return NULL; }
  fread(buf, 1, (size_t)tam, fp);
  buf[tam] = '\0';
  fclose(fp);
  if (tamano) *tamano = tam;
  return buf;
}

int contar_lineas(const char *ruta) {
  FILE *fp = fopen(ruta, "r");
  if (fp == NULL) return -1;
  int lineas = 0, c;
  while ((c = fgetc(fp)) != EOF) {
    if (c == '\n') lineas++;
  }
  fclose(fp);
  return lineas;
}
