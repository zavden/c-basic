#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <emscripten.h>

// Ejemplo completo: calculadora de vectores con UI web.
// Combina todos los conceptos: KEEPALIVE, EM_JS, HEAP, callbacks.
//
// Compilar:
//   emcc 15_interop_completo.c -o 15.html \
//     -s EXPORTED_FUNCTIONS="['_main','_malloc','_free','_vec_crear','_vec_destruir','_vec_sumar','_vec_escalar','_vec_magnitud','_vec_dot','_vec_obtener_x','_vec_obtener_y']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1 -lm

typedef struct {
  float x, y;
} Vec2;

EMSCRIPTEN_KEEPALIVE
Vec2* vec_crear(float x, float y) {
  Vec2 *v = malloc(sizeof(Vec2));
  if (v == NULL) return NULL;
  v->x = x;
  v->y = y;
  return v;
}

EMSCRIPTEN_KEEPALIVE
void vec_destruir(Vec2 *v) {
  free(v);
}

EMSCRIPTEN_KEEPALIVE
Vec2* vec_sumar(Vec2 *a, Vec2 *b) {
  Vec2 *r = malloc(sizeof(Vec2));
  if (r == NULL) return NULL;
  r->x = a->x + b->x;
  r->y = a->y + b->y;
  return r;
}

EMSCRIPTEN_KEEPALIVE
void vec_escalar(Vec2 *v, float s) {
  v->x *= s;
  v->y *= s;
}

EMSCRIPTEN_KEEPALIVE
float vec_magnitud(Vec2 *v) {
  return sqrtf(v->x * v->x + v->y * v->y);
}

EMSCRIPTEN_KEEPALIVE
float vec_dot(Vec2 *a, Vec2 *b) {
  return a->x * b->x + a->y * b->y;
}

EMSCRIPTEN_KEEPALIVE
float vec_obtener_x(Vec2 *v) { return v->x; }

EMSCRIPTEN_KEEPALIVE
float vec_obtener_y(Vec2 *v) { return v->y; }

// Crear la UI con EM_ASM
void crear_ui() {
  EM_ASM({
    var container = document.createElement('div');
    container.style.cssText = 'margin:20px;padding:24px;background:#16213e;border-radius:12px;font-family:sans-serif;color:white;max-width:500px;';

    container.innerHTML = '<h2 style="color:#00d4ff;margin-top:0">Calculadora de Vectores (C + JS)</h2>'
      + '<div style="display:grid;grid-template-columns:1fr 1fr;gap:12px;margin-bottom:16px">'
      + '<div><label>Vector A: </label><br><input id="ax" type="number" value="3" style="width:60px"> , <input id="ay" type="number" value="4" style="width:60px"></div>'
      + '<div><label>Vector B: </label><br><input id="bx" type="number" value="1" style="width:60px"> , <input id="by" type="number" value="2" style="width:60px"></div>'
      + '</div>'
      + '<button id="btnCalc" style="padding:10px 20px;background:#00d4ff;border:none;border-radius:6px;color:#000;font-weight:bold;cursor:pointer">Calcular</button>'
      + '<pre id="resultado" style="background:#0f3460;padding:12px;border-radius:6px;margin-top:12px;min-height:100px"></pre>';

    document.body.appendChild(container);

    document.getElementById('btnCalc').onclick = function() {
      var ax = parseFloat(document.getElementById('ax').value) || 0;
      var ay = parseFloat(document.getElementById('ay').value) || 0;
      var bx = parseFloat(document.getElementById('bx').value) || 0;
      var by = parseFloat(document.getElementById('by').value) || 0;

      // Crear vectores en C
      var va = Module._vec_crear(ax, ay);
      var vb = Module._vec_crear(bx, by);

      // Calcular
      var magA = Module._vec_magnitud(va);
      var magB = Module._vec_magnitud(vb);
      var dot = Module._vec_dot(va, vb);

      var vSuma = Module._vec_sumar(va, vb);
      var sx = Module._vec_obtener_x(vSuma);
      var sy = Module._vec_obtener_y(vSuma);

      // Mostrar resultados
      var out = '';
      out += 'A = (' + ax.toFixed(2) + ', ' + ay.toFixed(2) + ')\n';
      out += 'B = (' + bx.toFixed(2) + ', ' + by.toFixed(2) + ')\n\n';
      out += '|A| = ' + magA.toFixed(4) + '\n';
      out += '|B| = ' + magB.toFixed(4) + '\n';
      out += 'A · B = ' + dot.toFixed(4) + '\n';
      out += 'A + B = (' + sx.toFixed(2) + ', ' + sy.toFixed(2) + ')\n';

      document.getElementById('resultado').textContent = out;

      // Liberar memoria C
      Module._vec_destruir(va);
      Module._vec_destruir(vb);
      Module._vec_destruir(vSuma);
    };
  });
}

int main() {
  printf("=== Interop completo: calculadora de vectores ===\n\n");
  printf("Creando UI interactiva...\n");
  crear_ui();
  printf("UI lista. Ingresa vectores y presiona Calcular.\n");
  printf("Las operaciones se ejecutan en C, la UI en JavaScript.\n");
  return 0;
}
