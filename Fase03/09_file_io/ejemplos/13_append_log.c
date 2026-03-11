#include <stdio.h>
#include <time.h>
#include <string.h>

// Patrón de logging a archivo: abrir con "a" (append), escribir, cerrar.
// Cada escritura abre y cierra el archivo para no perder datos ante un crash.

typedef enum {
  LOG_INFO,
  LOG_WARN,
  LOG_ERROR,
} NivelLog;

const char *nivel_str(NivelLog n) {
  switch (n) {
    case LOG_INFO:  return "INFO ";
    case LOG_WARN:  return "WARN ";
    case LOG_ERROR: return "ERROR";
    default:        return "?????";
  }
}

void obtener_timestamp(char *buf, size_t tam) {
  time_t ahora = time(NULL);
  struct tm *t = localtime(&ahora);
  if (t != NULL) {
    strftime(buf, tam, "%Y-%m-%d %H:%M:%S", t);
  } else {
    snprintf(buf, tam, "????-??-?? ??:??:??");
  }
}

int log_escribir(const char *ruta, NivelLog nivel, const char *mensaje) {
  FILE *fp = fopen(ruta, "a");
  if (fp == NULL) {
    perror("log_escribir");
    return -1;
  }

  char ts[32];
  obtener_timestamp(ts, sizeof(ts));

  fprintf(fp, "[%s] [%s] %s\n", ts, nivel_str(nivel), mensaje);
  fclose(fp);  // Cerrar inmediatamente (flush implícito)
  return 0;
}

void log_mostrar(const char *ruta) {
  FILE *fp = fopen(ruta, "r");
  if (fp == NULL) {
    printf("  (archivo de log vacio o no existe)\n");
    return;
  }

  char linea[512];
  while (fgets(linea, sizeof(linea), fp) != NULL) {
    printf("  %s", linea);
  }
  fclose(fp);
}

int log_contar_errores(const char *ruta) {
  FILE *fp = fopen(ruta, "r");
  if (fp == NULL) return 0;

  int errores = 0;
  char linea[512];
  while (fgets(linea, sizeof(linea), fp) != NULL) {
    if (strstr(linea, "[ERROR]") != NULL) {
      errores++;
    }
  }
  fclose(fp);
  return errores;
}

int main() {
  printf("=== Logging a archivo ===\n\n");

  const char *log_file = "/tmp/app.log";

  // Limpiar log anterior
  FILE *fp = fopen(log_file, "w");
  if (fp != NULL) fclose(fp);

  // Escribir varios mensajes de log
  printf("--- Escribir mensajes ---\n");
  log_escribir(log_file, LOG_INFO,  "Aplicacion iniciada");
  log_escribir(log_file, LOG_INFO,  "Cargando configuracion...");
  log_escribir(log_file, LOG_WARN,  "Archivo de cache no encontrado");
  log_escribir(log_file, LOG_INFO,  "Servidor escuchando en puerto 8080");
  log_escribir(log_file, LOG_ERROR, "Conexion rechazada: timeout");
  log_escribir(log_file, LOG_INFO,  "Cliente conectado: 192.168.1.50");
  log_escribir(log_file, LOG_ERROR, "Error de base de datos: tabla no existe");
  log_escribir(log_file, LOG_INFO,  "Aplicacion detenida");

  printf("  8 mensajes escritos en %s\n\n", log_file);

  // Mostrar contenido del log
  printf("--- Contenido del log ---\n");
  log_mostrar(log_file);

  // Contar errores
  printf("\n--- Estadisticas ---\n");
  printf("  Errores encontrados: %d\n", log_contar_errores(log_file));

  printf("\n=== Patron de logging ===\n");
  printf("1. Abrir con \"a\" (append, no trunca).\n");
  printf("2. Escribir una linea con timestamp.\n");
  printf("3. Cerrar inmediatamente (flush ante crash).\n");
  printf("4. Cada llamada abre/cierra (seguro pero lento).\n");
  printf("   Para alto rendimiento: mantener abierto + fflush.\n");

  return 0;
}
