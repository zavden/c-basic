#include <stdio.h>
#include "logger.h"
#include "config.h"

void log_info(const char *msg) {
  printf("[INFO ] [%s] %s\n", APP_NAME, msg);
}

void log_warn(const char *msg) {
  printf("[WARN ] [%s] %s\n", APP_NAME, msg);
}

void log_error(const char *msg) {
  fprintf(stderr, "[ERROR] [%s] %s\n", APP_NAME, msg);
}
