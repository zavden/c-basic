#ifndef APP_H
#define APP_H

typedef struct {
  const char *nombre;
  const char *version;
  int inicializada;
} App;

void app_init(App *app, const char *nombre, const char *version);
void app_info(const App *app);

#endif
