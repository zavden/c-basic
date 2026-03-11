#include <stdio.h>
#include <emscripten.h>

// Escribir datos desde JavaScript a C usando HEAPF32.
//
// Compilar:
//   emcc 08_heap_escritura.c -o 08.html \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1
//
// En el navegador (F12 → Console):
//   const ptr = Module._obtener_buffer();
//   // Escribir 5 valores desde JS
//   Module.HEAPF32[(ptr>>2)+0] = 10.5;
//   Module.HEAPF32[(ptr>>2)+1] = 20.5;
//   Module.HEAPF32[(ptr>>2)+2] = 30.5;
//   Module.HEAPF32[(ptr>>2)+3] = 40.5;
//   Module.HEAPF32[(ptr>>2)+4] = 50.5;
//   // Llamar función C que procesa los datos
//   Module._procesar_buffer(5)

#define MAX_BUFFER 100

EMSCRIPTEN_KEEPALIVE
float buffer[MAX_BUFFER];

EMSCRIPTEN_KEEPALIVE
float* obtener_buffer() {
  return buffer;
}

EMSCRIPTEN_KEEPALIVE
void procesar_buffer(int n) {
  if (n > MAX_BUFFER) n = MAX_BUFFER;

  printf("--- Buffer recibido de JavaScript ---\n");
  float suma = 0, min = buffer[0], max = buffer[0];

  for (int i = 0; i < n; i++) {
    printf("  buffer[%d] = %.2f\n", i, buffer[i]);
    suma += buffer[i];
    if (buffer[i] < min) min = buffer[i];
    if (buffer[i] > max) max = buffer[i];
  }

  printf("\n  Cantidad: %d\n", n);
  printf("  Suma:     %.2f\n", suma);
  printf("  Promedio: %.2f\n", suma / n);
  printf("  Min:      %.2f\n", min);
  printf("  Max:      %.2f\n", max);
}

EMSCRIPTEN_KEEPALIVE
void llenar_con_cuadrados(int n) {
  if (n > MAX_BUFFER) n = MAX_BUFFER;
  for (int i = 0; i < n; i++) {
    buffer[i] = (float)(i * i);
  }
  printf("Buffer llenado con %d cuadrados.\n", n);
  printf("JS puede leerlos con HEAPF32.\n");
}

int main() {
  printf("=== Escribir HEAP desde JavaScript ===\n\n");

  printf("Instrucciones:\n\n");
  printf("1. Obtener puntero al buffer:\n");
  printf("   const ptr = Module._obtener_buffer();\n\n");
  printf("2. Escribir valores desde JS:\n");
  printf("   for (let i=0; i<5; i++)\n");
  printf("     Module.HEAPF32[(ptr>>2)+i] = (i+1) * 10.5;\n\n");
  printf("3. Llamar funcion C que lee los datos:\n");
  printf("   Module._procesar_buffer(5);\n\n");
  printf("4. O llenar desde C y leer en JS:\n");
  printf("   Module._llenar_con_cuadrados(10);\n");
  printf("   for (let i=0; i<10; i++)\n");
  printf("     console.log(Module.HEAPF32[(ptr>>2)+i]);\n");

  return 0;
}
