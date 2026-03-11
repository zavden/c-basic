#ifndef SHADER_LOADER_H
#define SHADER_LOADER_H

#include <stdlib.h>

// Carga un archivo de shader completo a memoria.
// Retorna el contenido como string (el llamante hace free).
// Retorna NULL si hay error.
char *cargar_shader(const char *ruta, long *tamano_out);

#endif
