// RETO 05: Mini-aplicación interactiva con C + JavaScript
//
// Tu tarea:
// Crear una aplicación web interactiva donde:
//   - La LÓGICA se implementa en C (cálculos, datos, algoritmos)
//   - La UI se implementa en JavaScript (DOM, eventos, visualización)
//
// REQUISITOS:
// 1. Al menos 3 funciones C exportadas con EMSCRIPTEN_KEEPALIVE
// 2. Al menos 1 uso de EM_JS o EM_ASM para interactuar con el DOM
// 3. Pasar al menos 1 array o buffer entre JS y C (_malloc/_free)
// 4. La página debe tener inputs y botones interactivos
// 5. El programa debe funcionar completamente en el navegador
//
// IDEAS:
// - Conversor de unidades (temperatura, longitud, peso)
// - Generador de contraseñas con criterios configurables
// - Analizador de texto (frecuencia de caracteres, palabras)
// - Mini hoja de cálculo (operaciones en un grid de números)
// - Ordenador visual (mostrar pasos de bubble sort)
//
// Compilar:
//   emcc 05_mini_app_interactiva.c -o 05.html \
//     -s EXPORTED_FUNCTIONS="['_main','_malloc','_free']" \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1 -lm
//
// PLANTILLA (modifica todo lo que quieras):

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <emscripten.h>

// TODO: Define tus funciones exportadas aquí

EMSCRIPTEN_KEEPALIVE
int ejemplo_funcion(int param) {
  printf("TODO: implementar logica\n");
  return param;
}

// TODO: Define funciones EM_JS para la UI

EM_JS(void, crear_interfaz, (), {
  var container = document.createElement('div');
  container.style.cssText = 'margin:20px;padding:24px;background:#16213e;border-radius:12px;font-family:sans-serif;color:white;max-width:600px;';
  container.innerHTML = '<h2 style="color:#00d4ff">Mini App (TODO: tu titulo)</h2>'
    + '<p>TODO: implementar interfaz</p>'
    + '<button onclick="Module._ejemplo_funcion(42)">Test</button>'
    + '<pre id="output" style="background:#0f3460;padding:12px;border-radius:6px;margin-top:12px">Output...</pre>';
  document.body.appendChild(container);
});

int main() {
  printf("=== Mini App Interactiva ===\n\n");
  crear_interfaz();
  printf("Interfaz creada. Implementa tu logica.\n");
  return 0;
}

// DESCRIPCIÓN DE TU APP:
// ___
//
// FUNCIONES C EXPORTADAS:
// 1. ___
// 2. ___
// 3. ___
//
// ¿QUÉ DATOS PASAS ENTRE JS Y C?
// ___
