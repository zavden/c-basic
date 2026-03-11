#include <stdio.h>
#include <math.h>

// Compilar sin filesystem para reducir tamaño.
//
// Con filesystem (default):
//   emcc 03_no_filesystem.c -o build/03_con_fs.html -Os -lm
//
// Sin filesystem:
//   emcc 03_no_filesystem.c -o build/03_sin_fs.html -Os -s NO_FILESYSTEM=1 -lm
//
// Comparar:
//   ls -lh build/03_con_fs.js build/03_sin_fs.js
//   → El .js sin FS debería ser ~20-30 KB más pequeño

typedef struct {
  double real, imag;
} Complejo;

Complejo complejo_crear(double r, double i) {
  return (Complejo){r, i};
}

Complejo complejo_mul(Complejo a, Complejo b) {
  return (Complejo){
    a.real * b.real - a.imag * b.imag,
    a.real * b.imag + a.imag * b.real
  };
}

Complejo complejo_sum(Complejo a, Complejo b) {
  return (Complejo){a.real + b.real, a.imag + b.imag};
}

double complejo_abs(Complejo z) {
  return sqrt(z.real * z.real + z.imag * z.imag);
}

int mandelbrot_iter(Complejo c, int max_iter) {
  Complejo z = {0.0, 0.0};
  for (int i = 0; i < max_iter; i++) {
    z = complejo_sum(complejo_mul(z, z), c);
    if (complejo_abs(z) > 2.0) return i;
  }
  return max_iter;
}

int main() {
  printf("=== Sin filesystem: -s NO_FILESYSTEM=1 ===\n\n");

  // Mandelbrot ASCII art
  int ancho = 60, alto = 20;
  int max_iter = 50;
  const char *chars = " .:-=+*#%@";
  int n_chars = 10;

  printf("Conjunto de Mandelbrot (%dx%d, %d iter):\n\n", ancho, alto, max_iter);

  for (int y = 0; y < alto; y++) {
    for (int x = 0; x < ancho; x++) {
      double cx = -2.0 + 3.0 * x / ancho;
      double cy = -1.0 + 2.0 * y / alto;
      Complejo c = complejo_crear(cx, cy);
      int iter = mandelbrot_iter(c, max_iter);
      int idx = iter * (n_chars - 1) / max_iter;
      putchar(chars[idx]);
    }
    putchar('\n');
  }

  printf("\nEste programa no usa archivos.\n");
  printf("Compila con -s NO_FILESYSTEM=1 para ahorrar ~25 KB en el .js\n");

  return 0;
}
