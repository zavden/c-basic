#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

// Ejemplo completo de una función escrita con TODAS las prácticas
// de seguridad aplicadas. Compara la versión insegura con la segura.

// =====================================================
//  VERSION INSEGURA (todo lo que NO debes hacer)
// =====================================================
/*
char *procesar_entrada_MAL(char *input) {
    char buffer[100];
    strcpy(buffer, input);        // Sin verificar tamaño
    int n = atoi(buffer);         // Sin validación
    char *resultado = malloc(n);  // Sin verificar overflow ni NULL
    sprintf(resultado, "Valor: %s", input);  // Sin límite
    return resultado;             // ¿Quién hace free?
}
*/

// =====================================================
//  VERSION SEGURA (todas las buenas prácticas)
// =====================================================

// Documentar: el llamante es responsable de hacer free del resultado.
// Retorna NULL en caso de error.
char *procesar_entrada_BIEN(const char *input, int max_valor) {
  // 1. Verificar argumentos
  if (input == NULL) {
    fprintf(stderr, "procesar: input es NULL\n");
    return NULL;
  }

  size_t input_len = strlen(input);
  if (input_len == 0) {
    fprintf(stderr, "procesar: input esta vacio\n");
    return NULL;
  }
  if (input_len > 50) {
    fprintf(stderr, "procesar: input demasiado largo (%zu > 50)\n", input_len);
    return NULL;
  }

  // 2. Copiar a buffer local con límite
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%s", input);

  // 3. Convertir con validación completa
  char *end;
  errno = 0;
  long val = strtol(buffer, &end, 10);

  if (end == buffer || *end != '\0') {
    fprintf(stderr, "procesar: '%s' no es un numero valido\n", buffer);
    return NULL;
  }
  if (errno == ERANGE || val < 0 || val > max_valor) {
    fprintf(stderr, "procesar: %ld fuera de rango [0, %d]\n", val, max_valor);
    return NULL;
  }

  // 4. Calcular tamaño del resultado con verificación de overflow
  int necesarios = snprintf(NULL, 0, "Valor procesado: %ld", val);
  if (necesarios < 0) {
    fprintf(stderr, "procesar: error de formato\n");
    return NULL;
  }

  // 5. Reservar con verificación de NULL
  size_t tam = (size_t)necesarios + 1;
  char *resultado = malloc(tam);
  if (resultado == NULL) {
    fprintf(stderr, "procesar: sin memoria para %zu bytes\n", tam);
    return NULL;
  }

  // 6. Construir resultado con límite
  snprintf(resultado, tam, "Valor procesado: %ld", val);

  return resultado;  // Ownership transferido al llamante
}

int main() {
  printf("=== Funcion defensiva completa ===\n\n");

  // Casos de prueba
  const char *tests[] = {
    "42",                     // OK
    "999",                    // OK
    "-5",                     // Fuera de rango
    "abc",                    // No es número
    "12abc",                  // Número parcial
    "",                       // Vacío
    NULL,                     // NULL
    "99999999999999999999",   // Overflow
  };
  int n_tests = 8;

  for (int i = 0; i < n_tests; i++) {
    printf("--- Test %d: \"%s\" ---\n", i + 1,
           tests[i] ? tests[i] : "(NULL)");

    char *resultado = procesar_entrada_BIEN(tests[i], 1000);

    if (resultado != NULL) {
      printf("  Resultado: %s\n", resultado);
      free(resultado);
    } else {
      printf("  Rechazado (ver error arriba).\n");
    }
    printf("\n");
  }

  printf("=== Checklist de funcion defensiva ===\n");
  printf("  [x] Verificar punteros NULL\n");
  printf("  [x] Verificar longitud de strings\n");
  printf("  [x] Copiar con snprintf (no strcpy)\n");
  printf("  [x] Convertir con strtol (no atoi)\n");
  printf("  [x] Verificar rango de valores\n");
  printf("  [x] Calcular tamano antes de malloc\n");
  printf("  [x] Verificar retorno de malloc\n");
  printf("  [x] Documentar ownership de memoria\n");
  printf("  [x] Usar const en parametros de solo lectura\n");

  return 0;
}
