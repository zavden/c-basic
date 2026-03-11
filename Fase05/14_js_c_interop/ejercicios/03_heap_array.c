// RETO 03: Pasar arrays entre JavaScript y C via HEAP
//
// Tu tarea:
// 1. Implementar las funciones C marcadas con TODO
// 2. Compilar:
//    emcc 03_heap_array.c -o 03.html \
//      -s EXPORTED_FUNCTIONS="['_main','_malloc','_free','_ordenar_array','_buscar_valor','_estadisticas']" \
//      -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//      -s NO_EXIT_RUNTIME=1 -lm
// 3. En la consola (F12), ejecutar:
//    // Crear array en JS
//    const datos = new Int32Array([42, 17, 93, 5, 28, 71, 3, 88, 55, 12]);
//    const ptr = Module._malloc(datos.length * 4);
//    Module.HEAP32.set(datos, ptr >> 2);
//
//    // Ordenar en C
//    Module._ordenar_array(ptr, datos.length);
//
//    // Leer resultado en JS
//    for (let i = 0; i < datos.length; i++)
//      console.log(Module.HEAP32[(ptr >> 2) + i]);
//
//    Module._free(ptr);
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <emscripten.h>

// TODO: Implementar bubble sort ascendente
EMSCRIPTEN_KEEPALIVE
void ordenar_array(int *arr, int n) {
  // TODO: ordenar arr[] de menor a mayor
  // Hint: bubble sort con dos for anidados y swap
  printf("ordenar_array: TODO - implementar\n");
}

// TODO: Implementar búsqueda lineal
// Retorna el índice donde se encuentra 'valor', o -1 si no está
EMSCRIPTEN_KEEPALIVE
int buscar_valor(int *arr, int n, int valor) {
  // TODO
  printf("buscar_valor: TODO - implementar\n");
  return -1;
}

// TODO: Implementar estadísticas de un array de floats
// Calcular: suma, promedio, min, max, desviación estándar
// Escribir los resultados en el array 'resultado' (5 floats)
// resultado[0] = suma, [1] = promedio, [2] = min, [3] = max, [4] = stddev
EMSCRIPTEN_KEEPALIVE
void estadisticas(float *datos, int n, float *resultado) {
  // TODO: calcular las 5 estadísticas y guardar en resultado[]
  printf("estadisticas: TODO - implementar\n");
}

int main() {
  printf("=== Arrays via HEAP ===\n\n");

  printf("Implementa las funciones y pruebalas desde la consola (F12).\n\n");

  // Test local con datos de prueba
  int test[] = {42, 17, 93, 5, 28};
  int n = 5;

  printf("Array original: ");
  for (int i = 0; i < n; i++) printf("%d ", test[i]);
  printf("\n");

  ordenar_array(test, n);

  printf("Ordenado: ");
  for (int i = 0; i < n; i++) printf("%d ", test[i]);
  printf("\n");

  int idx = buscar_valor(test, n, 28);
  printf("Buscar 28: indice = %d\n\n", idx);

  // Test estadísticas
  float ftest[] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f};
  float resultado[5];
  estadisticas(ftest, 5, resultado);

  printf("Estadisticas:\n");
  printf("  Suma: %.1f\n", resultado[0]);
  printf("  Promedio: %.1f\n", resultado[1]);
  printf("  Min: %.1f\n", resultado[2]);
  printf("  Max: %.1f\n", resultado[3]);
  printf("  Stddev: %.4f\n", resultado[4]);

  return 0;
}

// TODO: Responde aquí:
// 1. ¿Por qué usamos ptr >> 2 para HEAP32? ___
// 2. ¿Qué pasaría si olvidas Module._free(ptr)? ___
// 3. ¿Cómo leerías los 5 resultados de estadisticas desde JS? ___
