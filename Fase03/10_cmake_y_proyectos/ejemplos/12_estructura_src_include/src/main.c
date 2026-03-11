#include <stdio.h>
#include "app.h"

// Ejemplo de estructura src/ + include/ (la convención profesional).
// Los .c van en src/, los .h en include/.

int main() {
  printf("=== Estructura src/ + include/ ===\n\n");

  App app;
  app_init(&app, "MiApp", "1.0.0");
  app_info(&app);

  printf("\nEstructura del proyecto:\n");
  printf("  src/main.c     <- punto de entrada\n");
  printf("  src/app.c      <- implementacion\n");
  printf("  include/app.h  <- interfaz publica\n");
  printf("  Makefile       <- compilacion\n");

  return 0;
}
