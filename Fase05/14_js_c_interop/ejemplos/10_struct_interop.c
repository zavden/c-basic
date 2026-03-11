#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <emscripten.h>

// Acceder a structs de C desde JavaScript via HEAP.
//
// Compilar:
//   emcc 10_struct_interop.c -o 10.html \
//     -s EXPORTED_FUNCTIONS="['_main','_malloc','_free','_crear_punto','_obtener_punto','_distancia_puntos']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1 -lm
//
// En el navegador (F12 → Console):
//   const ptr = Module._crear_punto(3.0, 4.0, 42);
//   // Leer campos del struct
//   console.log('x =', Module.HEAPF32[(ptr>>2)+0]);  // offset 0
//   console.log('y =', Module.HEAPF32[(ptr>>2)+1]);  // offset 4
//   console.log('id =', Module.HEAP32[(ptr>>2)+2]);   // offset 8
//   Module._free(ptr);

typedef struct {
  float x;    // offset 0
  float y;    // offset 4
  int id;     // offset 8
} Punto;
// sizeof(Punto) = 12 bytes (3 campos de 4 bytes)

EMSCRIPTEN_KEEPALIVE
Punto* crear_punto(float x, float y, int id) {
  Punto *p = malloc(sizeof(Punto));
  if (p == NULL) return NULL;
  p->x = x;
  p->y = y;
  p->id = id;
  printf("Punto creado: id=%d, (%.2f, %.2f)\n", id, x, y);
  return p;
}

EMSCRIPTEN_KEEPALIVE
Punto punto_global = {10.0f, 20.0f, 1};

EMSCRIPTEN_KEEPALIVE
Punto* obtener_punto() {
  return &punto_global;
}

EMSCRIPTEN_KEEPALIVE
float distancia_puntos(Punto *a, Punto *b) {
  float dx = b->x - a->x;
  float dy = b->y - a->y;
  return sqrtf(dx * dx + dy * dy);
}

int main() {
  printf("=== Struct interop con JavaScript ===\n\n");

  printf("sizeof(Punto) = %zu bytes\n", sizeof(Punto));
  printf("Layout:\n");
  printf("  offset 0: float x  (4 bytes)\n");
  printf("  offset 4: float y  (4 bytes)\n");
  printf("  offset 8: int id   (4 bytes)\n\n");

  // Demostrar
  Punto *p = crear_punto(3.0f, 4.0f, 99);
  if (p != NULL) {
    printf("Punto: id=%d, pos=(%.2f, %.2f)\n", p->id, p->x, p->y);
    free(p);
  }

  printf("\nDesde JS (F12):\n\n");
  printf("// Crear punto en C, leer en JS\n");
  printf("const ptr = Module._crear_punto(3.0, 4.0, 42);\n");
  printf("const x = Module.HEAPF32[(ptr>>2)+0];\n");
  printf("const y = Module.HEAPF32[(ptr>>2)+1];\n");
  printf("const id = Module.HEAP32[(ptr>>2)+2];\n");
  printf("console.log(`Punto id=$${id}: ($${x}, $${y})`);\n");
  printf("Module._free(ptr);\n\n");

  printf("// Escribir un punto desde JS\n");
  printf("const p = Module._malloc(12); // sizeof(Punto)\n");
  printf("Module.HEAPF32[(p>>2)+0] = 7.0; // x\n");
  printf("Module.HEAPF32[(p>>2)+1] = 8.0; // y\n");
  printf("Module.HEAP32[(p>>2)+2] = 123;  // id\n");

  return 0;
}
