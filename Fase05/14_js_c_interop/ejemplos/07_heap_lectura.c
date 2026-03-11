#include <stdio.h>
#include <emscripten.h>

// Leer datos de C desde JavaScript usando HEAP32/HEAPF32.
//
// Compilar:
//   emcc 07_heap_lectura.c -o 07.html \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1
//
// En el navegador (F12 → Console):
//   const ptr = Module._obtener_enteros();
//   for (let i = 0; i < 5; i++)
//     console.log(Module.HEAP32[(ptr>>2)+i]);

EMSCRIPTEN_KEEPALIVE
int enteros[5] = {100, 200, 300, 400, 500};

EMSCRIPTEN_KEEPALIVE
float flotantes[4] = {1.5f, 2.5f, 3.5f, 4.5f};

EMSCRIPTEN_KEEPALIVE
double dobles[3] = {3.14159, 2.71828, 1.41421};

EMSCRIPTEN_KEEPALIVE
int* obtener_enteros() { return enteros; }

EMSCRIPTEN_KEEPALIVE
int obtener_n_enteros() { return 5; }

EMSCRIPTEN_KEEPALIVE
float* obtener_flotantes() { return flotantes; }

EMSCRIPTEN_KEEPALIVE
int obtener_n_flotantes() { return 4; }

EMSCRIPTEN_KEEPALIVE
double* obtener_dobles() { return dobles; }

EMSCRIPTEN_KEEPALIVE
int obtener_n_dobles() { return 3; }

int main() {
  printf("=== Leer HEAP desde JavaScript ===\n\n");

  printf("Arrays exportados:\n\n");

  printf("enteros[5] = {");
  for (int i = 0; i < 5; i++) printf("%s%d", i ? ", " : "", enteros[i]);
  printf("}\n");

  printf("flotantes[4] = {");
  for (int i = 0; i < 4; i++) printf("%s%.1f", i ? ", " : "", flotantes[i]);
  printf("}\n");

  printf("dobles[3] = {");
  for (int i = 0; i < 3; i++) printf("%s%.5f", i ? ", " : "", dobles[i]);
  printf("}\n");

  printf("\nDesde la consola (F12):\n\n");

  printf("// Leer enteros (HEAP32, dividir ptr por 4)\n");
  printf("const ptrI = Module._obtener_enteros();\n");
  printf("for (let i=0; i<5; i++)\n");
  printf("  console.log('enteros['+i+'] =', Module.HEAP32[(ptrI>>2)+i]);\n\n");

  printf("// Leer floats (HEAPF32, dividir ptr por 4)\n");
  printf("const ptrF = Module._obtener_flotantes();\n");
  printf("for (let i=0; i<4; i++)\n");
  printf("  console.log('flotantes['+i+'] =', Module.HEAPF32[(ptrF>>2)+i]);\n\n");

  printf("// Leer doubles (HEAPF64, dividir ptr por 8)\n");
  printf("const ptrD = Module._obtener_dobles();\n");
  printf("for (let i=0; i<3; i++)\n");
  printf("  console.log('dobles['+i+'] =', Module.HEAPF64[(ptrD>>3)+i]);\n");

  return 0;
}
