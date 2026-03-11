#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int main() {
  // Convertir entre strings y números es constante en programación.
  // Python: int("42"), str(42)
  // C: atoi(), strtol(), snprintf()

  // === String a número ===

  // atoi: simple pero sin validación de errores
  printf("=== atoi (simple, sin validacion) ===\n");
  printf("atoi(\"42\")    = %d\n", atoi("42"));
  printf("atoi(\"-7\")    = %d\n", atoi("-7"));
  printf("atoi(\"0\")     = %d\n", atoi("0"));
  printf("atoi(\"abc\")   = %d (retorna 0 si falla, igual que \"0\"!)\n",
         atoi("abc"));
  printf("atoi(\"12abc\") = %d (lee hasta que falla)\n", atoi("12abc"));

  // atof: string a double (mismos problemas)
  printf("\n=== atof (string a double) ===\n");
  printf("atof(\"3.14\")  = %f\n", atof("3.14"));
  printf("atof(\"abc\")   = %f (0.0 si falla)\n", atof("abc"));

  // strtol: string a long CON validación (la forma correcta)
  printf("\n=== strtol (con validacion de errores) ===\n");

  const char *tests[] = {"42", "-7", "abc", "12abc", "999999999999999999999",
                         ""};
  int n_tests = 6;

  for (int i = 0; i < n_tests; i++) {
    char *fin;
    errno = 0;  // Resetear errno antes de la llamada
    long valor = strtol(tests[i], &fin, 10);

    printf("strtol(\"%s\"):\n", tests[i]);

    if (tests[i][0] == '\0') {
      printf("  String vacio.\n");
    } else if (*fin != '\0') {
      printf("  Parcial: %ld, texto restante: \"%s\"\n", valor, fin);
    } else if (errno != 0) {
      printf("  Overflow/error.\n");
    } else {
      printf("  OK: %ld\n", valor);
    }
  }

  // strtol con diferentes bases
  printf("\n=== strtol con diferentes bases ===\n");
  printf("Base 10: strtol(\"255\", NULL, 10)  = %ld\n",
         strtol("255", NULL, 10));
  printf("Base 16: strtol(\"FF\", NULL, 16)   = %ld\n",
         strtol("FF", NULL, 16));
  printf("Base  8: strtol(\"377\", NULL, 8)   = %ld\n",
         strtol("377", NULL, 8));
  printf("Base  2: strtol(\"1111\", NULL, 2)  = %ld\n",
         strtol("1111", NULL, 2));
  printf("Auto:    strtol(\"0xFF\", NULL, 0)  = %ld (detecta prefijo)\n",
         strtol("0xFF", NULL, 0));

  // === Número a string ===
  printf("\n=== Numero a string (snprintf) ===\n");
  char buffer[50];

  snprintf(buffer, sizeof(buffer), "%d", 42);
  printf("int -> string: \"%s\"\n", buffer);

  snprintf(buffer, sizeof(buffer), "%.2f", 3.14159);
  printf("double -> string: \"%s\"\n", buffer);

  snprintf(buffer, sizeof(buffer), "0x%X", 255);
  printf("int -> hex string: \"%s\"\n", buffer);

  return 0;
}
