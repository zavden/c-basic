#include <stdio.h>
#include <math.h>

// Usar un HTML personalizado en vez del shell por defecto de Emscripten.
//
// Compilar con shell personalizado:
//   emcc 14_custom_shell.c -o 14_custom.html --shell-file 14_shell.html -lm
//
// Compilar con shell por defecto (para comparar):
//   emcc 14_custom_shell.c -o 14_default.html -lm
//
// El archivo 14_shell.html debe existir (ver archivo adjunto).
// Debe contener el placeholder {{{ SCRIPT }}} donde Emscripten
// insertará el tag <script> que carga el glue code.
//
// Si no tienes el shell personalizado, compila sin --shell-file:
//   emcc 14_custom_shell.c -o 14.html -lm

void imprimir_tabla_seno(int pasos) {
  printf("  Angulo  |  sin(x)   |  cos(x)\n");
  printf("  --------+-----------+---------\n");
  double pi = acos(-1.0);
  for (int i = 0; i <= pasos; i++) {
    double angulo = (double)i / pasos * 2.0 * pi;
    double grados = angulo * 180.0 / pi;
    printf("  %6.1f° | %+.6f | %+.6f\n",
           grados, sin(angulo), cos(angulo));
  }
}

int main() {
  printf("=== Shell HTML personalizado ===\n\n");

  printf("Este programa genera output que aparece en el HTML.\n");
  printf("Con --shell-file puedes controlar la pagina completa.\n\n");

  imprimir_tabla_seno(12);

  printf("\n--- Constantes ---\n");
  double pi = acos(-1.0);
  double e = exp(1.0);
  double phi = (1.0 + sqrt(5.0)) / 2.0;
  printf("  pi  = %.15f\n", pi);
  printf("  e   = %.15f\n", e);
  printf("  phi = %.15f (proporcion aurea)\n", phi);

  return 0;
}
