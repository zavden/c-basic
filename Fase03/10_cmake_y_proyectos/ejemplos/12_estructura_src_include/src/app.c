#include <stdio.h>
#include "app.h"

void app_init(App *app, const char *nombre, const char *version) {
  app->nombre = nombre;
  app->version = version;
  app->inicializada = 1;
  printf("App '%s' v%s inicializada.\n", nombre, version);
}

void app_info(const App *app) {
  printf("App: %s\n", app->nombre);
  printf("Version: %s\n", app->version);
  printf("Estado: %s\n", app->inicializada ? "OK" : "No inicializada");
}
