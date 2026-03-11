// RETO 05: Mini-proyecto de la Fase 5
//
// Tu tarea:
// Tomar un programa de las Fases 2-4 y convertirlo en una
// aplicación web optimizada. Debe cumplir estos requisitos:
//
// REQUISITOS FUNCIONALES:
// 1. Al menos 3 funciones exportadas con EMSCRIPTEN_KEEPALIVE
// 2. Usar structs y memoria dinámica (malloc/free)
// 3. Producir output correcto en el navegador
// 4. Compilar limpio con gcc Y con emcc
//
// REQUISITOS DE OPTIMIZACIÓN:
// 5. Compilar con -Os o -O2
// 6. Usar --closure 1
// 7. Usar -s NO_FILESYSTEM=1 (si no usas archivos)
// 8. Listar solo las funciones necesarias en EXPORTED_FUNCTIONS
// 9. Tamaño del .wasm menor a 20 KB
//
// REQUISITOS DE INSPECCIÓN:
// 10. Ejecutar wasm-objdump -x y documentar los exports
// 11. Comparar tamaños entre -O0 y tu versión optimizada
//
// ENTREGABLES:
// 1. Tu archivo .c completo
// 2. El comando exacto de compilación (emcc ...)
// 3. Tabla de tamaños (.wasm, .js) para -O0 y tu versión optimizada
// 4. Output de wasm-objdump -x | grep Export
//
// PLANTILLA (modifica todo):

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define EXPORT
#endif

// TODO: Define tus tipos
typedef struct {
  double x, y;
} MiTipo;

// TODO: Implementa al menos 3 funciones exportadas

EXPORT
MiTipo* crear(double x, double y) {
  MiTipo *obj = malloc(sizeof(MiTipo));
  if (obj == NULL) return NULL;
  obj->x = x;
  obj->y = y;
  return obj;
}

EXPORT
void destruir(MiTipo *obj) {
  free(obj);
}

EXPORT
double calcular(MiTipo *obj) {
  // TODO: tu cálculo aquí
  return sqrt(obj->x * obj->x + obj->y * obj->y);
}

int main() {
  printf("=== Mini-proyecto Fase 5 ===\n\n");

#ifdef __EMSCRIPTEN__
  printf("Ejecutando en: WebAssembly\n\n");
#else
  printf("Ejecutando en: Nativo\n\n");
#endif

  // TODO: demostrar tu programa
  MiTipo *obj = crear(3.0, 4.0);
  if (obj != NULL) {
    printf("Resultado: %.4f\n", calcular(obj));
    destruir(obj);
  }

  printf("\nTODO: implementar tu mini-proyecto aqui.\n");
  return 0;
}

// DOCUMENTACIÓN DE TU PROYECTO:
//
// Nombre: ___
// Descripción: ___
//
// Comando de compilación:
//   emcc ... -o build/proyecto.html
//
// Tamaños:
//   | Versión | .wasm | .js |
//   |---------|-------|-----|
//   | -O0     |       |     |
//   | Optim.  |       |     |
//
// Exports (wasm-objdump):
//   ___
