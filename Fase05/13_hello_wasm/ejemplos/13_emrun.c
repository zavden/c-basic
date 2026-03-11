#include <stdio.h>

// Usar emrun para compilar, servir y abrir automáticamente.
//
// emrun es una herramienta de Emscripten que:
// 1. Inicia un servidor HTTP local
// 2. Abre el navegador automáticamente
// 3. Captura stdout/stderr y los muestra en la terminal
//
// Uso:
//   emcc 13_emrun.c -o 13_emrun.html
//   emrun 13_emrun.html
//
// Con opciones:
//   emrun --port 9090 13_emrun.html           # Puerto específico
//   emrun --no_browser 13_emrun.html           # Sin abrir navegador
//   emrun --browser firefox 13_emrun.html      # Navegador específico
//
// Lo especial de emrun: stdout aparece TANTO en el navegador
// como en la terminal desde donde ejecutaste emrun.

int main() {
  printf("=== Usando emrun ===\n\n");

  printf("Si ejecutaste con emrun, este texto aparece en:\n");
  printf("  1. El textarea del navegador (shell de Emscripten)\n");
  printf("  2. La consola del navegador (F12 → Console)\n");
  printf("  3. La terminal donde ejecutaste emrun\n\n");

  // Generar algo de output para ver en los 3 lugares
  for (int i = 1; i <= 5; i++) {
    printf("  Linea %d: procesando frame %d...\n", i, i * 60);
  }

  printf("\n--- Tabla de cuadrados ---\n");
  for (int i = 1; i <= 10; i++) {
    printf("  %2d² = %3d\n", i, i * i);
  }

  // stderr va por separado
  fprintf(stderr, "\n[stderr] Este mensaje va a stderr\n");
  fprintf(stderr, "[stderr] En el navegador aparece en console.error\n");

  printf("\nFin del programa.\n");
  printf("emrun captura la salida y la muestra en la terminal.\n");

  return 0;
}
