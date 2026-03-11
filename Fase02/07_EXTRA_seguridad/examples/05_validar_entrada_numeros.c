#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

// Función de validación robusta: string → int con verificación completa
int leer_int_seguro(const char *prompt, int min, int max, int *resultado) {
  char linea[64];

  printf("%s", prompt);
  if (fgets(linea, sizeof(linea), stdin) == NULL) {
    return -1;  // Error de lectura o EOF
  }
  linea[strcspn(linea, "\n")] = '\0';

  // Verificar string vacío
  if (linea[0] == '\0') {
    printf("  Error: entrada vacia.\n");
    return -1;
  }

  // Convertir con strtol (validación completa)
  char *end;
  errno = 0;
  long valor = strtol(linea, &end, 10);

  // Verificar que se consumió todo el string
  if (*end != '\0') {
    printf("  Error: '%s' no es un numero valido (sobra: '%s').\n",
           linea, end);
    return -1;
  }

  // Verificar overflow de long
  if (errno == ERANGE) {
    printf("  Error: '%s' esta fuera del rango de long.\n", linea);
    return -1;
  }

  // Verificar rango personalizado
  if (valor < min || valor > max) {
    printf("  Error: %ld esta fuera del rango [%d, %d].\n", valor, min, max);
    return -1;
  }

  *resultado = (int)valor;
  return 0;
}

int main() {
  printf("=== Validacion robusta de numeros ===\n\n");

  // Demostrar con entradas problemáticas simuladas
  printf("--- Entradas problematicas (atoi vs strtol) ---\n\n");

  const char *tests[] = {
    "42", "-7", "0", "abc", "12abc", "99999999999", "", "  42"
  };
  int n_tests = 8;

  for (int i = 0; i < n_tests; i++) {
    printf("Input: \"%s\"\n", tests[i]);

    // atoi: sin validación (MALO)
    int val_atoi = atoi(tests[i]);
    printf("  atoi() = %d", val_atoi);
    if (strcmp(tests[i], "abc") == 0 || strcmp(tests[i], "") == 0) {
      printf("  (devuelve 0, igual que el input \"0\" → AMBIGUO)");
    }
    printf("\n");

    // strtol: con validación (BUENO)
    char *end;
    errno = 0;
    long val_strtol = strtol(tests[i], &end, 10);
    printf("  strtol() = %ld", val_strtol);

    if (tests[i][0] == '\0') {
      printf("  → RECHAZADO: string vacio");
    } else if (*end != '\0') {
      printf("  → RECHAZADO: texto extra '%s'", end);
    } else if (errno == ERANGE) {
      printf("  → RECHAZADO: overflow");
    } else {
      printf("  → ACEPTADO");
    }
    printf("\n\n");
  }

  // Lectura interactiva segura
  printf("--- Lectura interactiva segura ---\n");
  int edad;
  if (leer_int_seguro("Tu edad [0-150]: ", 0, 150, &edad) == 0) {
    printf("  Edad aceptada: %d\n", edad);
  } else {
    printf("  Entrada rechazada.\n");
  }

  printf("\n=== Regla ===\n");
  printf("NUNCA uses atoi() para entrada del usuario.\n");
  printf("SIEMPRE usa strtol() + verificacion de errores.\n");

  return 0;
}
