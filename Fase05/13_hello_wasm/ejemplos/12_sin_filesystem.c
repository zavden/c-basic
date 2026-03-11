#include <stdio.h>
#include <math.h>

// Compilar sin filesystem para reducir tamaño del binario.
//
// Con filesystem (default):
//   emcc 12_sin_filesystem.c -o 12_con_fs.html -lm
//   ls -lh 12_con_fs.wasm    → ~20-30 KB
//
// Sin filesystem:
//   emcc 12_sin_filesystem.c -o 12_sin_fs.html -lm -s NO_FILESYSTEM=1
//   ls -lh 12_sin_fs.wasm    → ~10-15 KB
//
// NOTA: sin filesystem, fopen/fread NO funcionan.
// Solo printf (que va a console.log) sigue funcionando.
//
// Esta optimización es útil cuando tu código solo hace
// cálculos y no necesita leer/escribir archivos.

typedef struct {
  double real, imag;
} Complejo;

Complejo complejo_sumar(Complejo a, Complejo b) {
  return (Complejo){a.real + b.real, a.imag + b.imag};
}

Complejo complejo_multiplicar(Complejo a, Complejo b) {
  return (Complejo){
    a.real * b.real - a.imag * b.imag,
    a.real * b.imag + a.imag * b.real,
  };
}

double complejo_modulo(Complejo z) {
  return sqrt(z.real * z.real + z.imag * z.imag);
}

void complejo_imprimir(const char *nombre, Complejo z) {
  if (z.imag >= 0)
    printf("  %s = %.4f + %.4fi\n", nombre, z.real, z.imag);
  else
    printf("  %s = %.4f - %.4fi\n", nombre, z.real, -z.imag);
}

int main() {
  printf("=== Sin filesystem (binario mas pequeno) ===\n\n");

  Complejo a = {3.0, 4.0};
  Complejo b = {1.0, -2.0};

  complejo_imprimir("a", a);
  complejo_imprimir("b", b);

  Complejo suma = complejo_sumar(a, b);
  Complejo prod = complejo_multiplicar(a, b);

  printf("\n--- Operaciones ---\n");
  complejo_imprimir("a + b", suma);
  complejo_imprimir("a * b", prod);

  printf("\n  |a| = %.4f\n", complejo_modulo(a));
  printf("  |b| = %.4f\n", complejo_modulo(b));

  // Serie de potencias de i
  printf("\n--- Potencias de i ---\n");
  Complejo i_unit = {0.0, 1.0};
  Complejo potencia = {1.0, 0.0};
  for (int n = 0; n < 8; n++) {
    printf("  i^%d = ", n);
    complejo_imprimir("", potencia);
    potencia = complejo_multiplicar(potencia, i_unit);
  }

  printf("\nEste programa no usa archivos.\n");
  printf("Compila con -s NO_FILESYSTEM=1 para reducir tamaño.\n");

  return 0;
}
