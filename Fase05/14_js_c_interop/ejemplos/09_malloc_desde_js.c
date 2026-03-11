#include <stdio.h>
#include <stdlib.h>
#include <emscripten.h>

// Usar _malloc y _free desde JavaScript para pasar buffers.
//
// Compilar:
//   emcc 09_malloc_desde_js.c -o 09.html \
//     -s EXPORTED_FUNCTIONS="['_main','_malloc','_free','_procesar_array','_transformar']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1
//
// En el navegador (F12 → Console):
//   // Crear array en JS y pasarlo a C
//   const datos = new Float32Array([1.0, 2.0, 3.0, 4.0, 5.0]);
//   const nBytes = datos.length * datos.BYTES_PER_ELEMENT;
//   const ptr = Module._malloc(nBytes);
//   Module.HEAPF32.set(datos, ptr >> 2);
//   Module._procesar_array(ptr, datos.length);
//   Module._free(ptr);

EMSCRIPTEN_KEEPALIVE
void procesar_array(float *datos, int n) {
  printf("--- Array recibido via _malloc ---\n");
  float suma = 0;
  for (int i = 0; i < n; i++) {
    printf("  datos[%d] = %.2f\n", i, datos[i]);
    suma += datos[i];
  }
  printf("  Suma = %.2f, Promedio = %.2f\n", suma, suma / n);
}

EMSCRIPTEN_KEEPALIVE
float* transformar(float *entrada, int n) {
  // Reservar memoria para resultado (JS debe hacer free)
  float *salida = malloc((size_t)n * sizeof(float));
  if (salida == NULL) return NULL;

  for (int i = 0; i < n; i++) {
    salida[i] = entrada[i] * entrada[i] + 1.0f;  // f(x) = x² + 1
  }

  printf("--- Transformado: f(x) = x^2 + 1 ---\n");
  for (int i = 0; i < n; i++) {
    printf("  f(%.1f) = %.1f\n", entrada[i], salida[i]);
  }

  return salida;  // JS debe liberar con _free(ptrOut)
}

int main() {
  printf("=== _malloc/_free desde JavaScript ===\n\n");

  printf("Patron completo para pasar arrays JS → C:\n\n");
  printf("// 1. Crear datos en JS\n");
  printf("const datos = new Float32Array([1, 2, 3, 4, 5]);\n\n");
  printf("// 2. Reservar memoria en Wasm\n");
  printf("const ptr = Module._malloc(datos.length * 4);\n\n");
  printf("// 3. Copiar datos al heap\n");
  printf("Module.HEAPF32.set(datos, ptr >> 2);\n\n");
  printf("// 4. Llamar funcion C\n");
  printf("Module._procesar_array(ptr, datos.length);\n\n");
  printf("// 5. Liberar memoria\n");
  printf("Module._free(ptr);\n\n");

  printf("--- Patron con retorno de buffer ---\n\n");
  printf("// C retorna puntero a nuevo buffer\n");
  printf("const ptrOut = Module._transformar(ptrIn, n);\n");
  printf("// Leer resultados\n");
  printf("for (let i=0; i<n; i++)\n");
  printf("  console.log(Module.HEAPF32[(ptrOut>>2)+i]);\n");
  printf("// Liberar AMBOS buffers\n");
  printf("Module._free(ptrIn);\n");
  printf("Module._free(ptrOut);\n");

  return 0;
}
