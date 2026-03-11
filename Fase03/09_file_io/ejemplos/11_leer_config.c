#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Leer un archivo de configuración simple: clave=valor
// Patrón muy común en aplicaciones reales.

#define MAX_CLAVE 64
#define MAX_VALOR 256
#define MAX_CONFIG 20

typedef struct {
  char clave[MAX_CLAVE];
  char valor[MAX_VALOR];
} ParConfig;

typedef struct {
  ParConfig pares[MAX_CONFIG];
  int count;
} Config;

int config_cargar(Config *cfg, const char *ruta) {
  FILE *fp = fopen(ruta, "r");
  if (fp == NULL) {
    perror("config_cargar");
    return -1;
  }

  cfg->count = 0;
  char linea[512];

  while (fgets(linea, sizeof(linea), fp) != NULL) {
    // Quitar \n
    linea[strcspn(linea, "\n")] = '\0';

    // Saltar líneas vacías y comentarios
    if (linea[0] == '\0' || linea[0] == '#') continue;

    // Buscar el '='
    char *igual = strchr(linea, '=');
    if (igual == NULL) continue;  // Línea inválida

    // Separar clave y valor
    *igual = '\0';
    const char *clave = linea;
    const char *valor = igual + 1;

    // Guardar
    if (cfg->count < MAX_CONFIG) {
      snprintf(cfg->pares[cfg->count].clave, MAX_CLAVE, "%s", clave);
      snprintf(cfg->pares[cfg->count].valor, MAX_VALOR, "%s", valor);
      cfg->count++;
    }
  }

  fclose(fp);
  return cfg->count;
}

const char *config_obtener(const Config *cfg, const char *clave,
                           const char *default_val) {
  for (int i = 0; i < cfg->count; i++) {
    if (strcmp(cfg->pares[i].clave, clave) == 0) {
      return cfg->pares[i].valor;
    }
  }
  return default_val;
}

int config_obtener_int(const Config *cfg, const char *clave, int default_val) {
  const char *val = config_obtener(cfg, clave, NULL);
  if (val == NULL) return default_val;
  char *end;
  long n = strtol(val, &end, 10);
  if (*end != '\0') return default_val;
  return (int)n;
}

void config_imprimir(const Config *cfg) {
  for (int i = 0; i < cfg->count; i++) {
    printf("  %s = %s\n", cfg->pares[i].clave, cfg->pares[i].valor);
  }
}

int main() {
  printf("=== Leer archivo de configuracion ===\n\n");

  // Crear un archivo de config de prueba
  FILE *fp = fopen("/tmp/app.conf", "w");
  if (fp == NULL) { perror("fopen"); return 1; }

  fprintf(fp, "# Configuracion de la aplicacion\n");
  fprintf(fp, "# Comentarios con #\n");
  fprintf(fp, "\n");
  fprintf(fp, "nombre=Mi Aplicacion\n");
  fprintf(fp, "version=2.1\n");
  fprintf(fp, "puerto=8080\n");
  fprintf(fp, "debug=true\n");
  fprintf(fp, "max_conexiones=100\n");
  fprintf(fp, "ruta_logs=/var/log/app.log\n");
  fclose(fp);

  printf("Archivo creado: /tmp/app.conf\n\n");

  // Cargar
  Config cfg;
  int n = config_cargar(&cfg, "/tmp/app.conf");
  if (n < 0) return 1;

  printf("--- Configuracion cargada (%d pares) ---\n", n);
  config_imprimir(&cfg);

  // Obtener valores
  printf("\n--- Obtener valores ---\n");
  printf("  nombre = \"%s\"\n", config_obtener(&cfg, "nombre", "sin nombre"));
  printf("  puerto = %d\n", config_obtener_int(&cfg, "puerto", 3000));
  printf("  max_conexiones = %d\n", config_obtener_int(&cfg, "max_conexiones", 10));
  printf("  debug = \"%s\"\n", config_obtener(&cfg, "debug", "false"));

  // Valor por defecto si no existe
  printf("  timeout = %d (default, no existe en config)\n",
         config_obtener_int(&cfg, "timeout", 30));

  printf("\n=== Patron ===\n");
  printf("1. Leer linea con fgets.\n");
  printf("2. Saltar vacias y comentarios.\n");
  printf("3. Buscar separador (= o :).\n");
  printf("4. Guardar clave/valor.\n");

  return 0;
}
