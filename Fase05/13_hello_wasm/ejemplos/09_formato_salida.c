#include <stdio.h>
#include <string.h>

// Distintos formatos de salida con emcc.
//
// Modo 1: HTML completo (shell de Emscripten)
//   emcc 09_formato_salida.c -o 09_full.html
//   → Genera 09_full.html + 09_full.js + 09_full.wasm
//   → El HTML incluye canvas, textarea y controles
//
// Modo 2: Solo JS + Wasm (tú provees el HTML)
//   emcc 09_formato_salida.c -o 09_module.js
//   → Genera 09_module.js + 09_module.wasm
//   → Necesitas crear tu propio HTML que cargue 09_module.js
//
// Modo 3: Solo Wasm (standalone)
//   emcc 09_formato_salida.c -o 09_standalone.wasm -s STANDALONE_WASM
//   → Genera solo 09_standalone.wasm
//   → Necesitas la API WebAssembly de JS para cargarlo
//
// Para este ejemplo, usa el modo 1 (HTML completo):
//   emcc 09_formato_salida.c -o 09.html

void linea_decorativa(char c, int ancho) {
  for (int i = 0; i < ancho; i++) putchar(c);
  putchar('\n');
}

void tabla_ascii(int desde, int hasta) {
  printf("  Dec  Hex  Char\n");
  printf("  ---  ---  ----\n");
  for (int i = desde; i <= hasta; i++) {
    if (i >= 32 && i <= 126) {
      printf("  %3d  %02X   '%c'\n", i, i, i);
    } else {
      printf("  %3d  %02X   (no imprimible)\n", i, i);
    }
  }
}

int main() {
  linea_decorativa('=', 40);
  printf("  Formatos de salida en Wasm\n");
  linea_decorativa('=', 40);

  // printf con distintos formatos
  printf("\n--- Formatos de printf ---\n");
  printf("  Entero:    %d\n", 42);
  printf("  Hex:       0x%08X\n", 255);
  printf("  Octal:     %o\n", 255);
  printf("  Float:     %.6f\n", 3.14159);
  printf("  Cientifico: %e\n", 6.022e23);
  printf("  String:    \"%s\"\n", "WebAssembly");
  printf("  Char:      '%c'\n", 'W');
  printf("  Ancho:     |%20s|\n", "alineado");
  printf("  Izquierda: |%-20s|\n", "alineado");

  // Tabla ASCII parcial
  printf("\n--- Tabla ASCII (65-90) ---\n");
  tabla_ascii(65, 90);

  // stderr también funciona
  fprintf(stderr, "\nEsto va a stderr (aparece en console.error)\n");

  linea_decorativa('-', 40);
  printf("Todo el formateo de printf funciona en Wasm.\n");
  linea_decorativa('-', 40);

  return 0;
}
