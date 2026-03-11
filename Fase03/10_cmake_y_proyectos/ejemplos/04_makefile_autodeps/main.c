#include <stdio.h>
#include "config.h"
#include "logger.h"

int main() {
  printf("=== Makefile con dependencias automaticas ===\n\n");

  printf("App: %s v%s\n", APP_NAME, APP_VERSION);
  printf("Max items: %d\n\n", MAX_ITEMS);

  log_info("Aplicacion iniciada");
  log_warn("Esto es una advertencia");
  log_error("Esto es un error simulado");

  return 0;
}
