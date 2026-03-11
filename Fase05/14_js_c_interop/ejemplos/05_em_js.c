#include <stdio.h>
#include <emscripten.h>

// EM_JS: declarar funciones JavaScript reutilizables desde C.
//
// Compilar:
//   emcc 05_em_js.c -o 05.html -s NO_EXIT_RUNTIME=1
//
// EM_JS es mejor que EM_ASM cuando necesitas funciones
// reutilizables con nombre y parámetros claros.

// Funciones JS declaradas con EM_JS
EM_JS(int, obtener_hora, (), {
  return new Date().getHours();
});

EM_JS(int, obtener_minutos, (), {
  return new Date().getMinutes();
});

EM_JS(double, js_random_rango, (double min, double max), {
  return min + Math.random() * (max - min);
});

EM_JS(void, js_log, (const char *msg), {
  console.log('[C→JS] ' + UTF8ToString(msg));
});

EM_JS(void, js_crear_boton, (const char *texto, const char *color), {
  var btn = document.createElement('button');
  btn.textContent = UTF8ToString(texto);
  btn.style.cssText = 'padding:12px 24px;margin:8px;border:none;border-radius:6px;color:white;font-size:14px;cursor:pointer;background:' + UTF8ToString(color);
  btn.onclick = function() { alert('Boton "' + btn.textContent + '" clickeado!'); };
  document.body.appendChild(btn);
});

EM_JS(int, js_prompt_numero, (const char *pregunta), {
  var resp = prompt(UTF8ToString(pregunta));
  return parseInt(resp) || 0;
});

int main() {
  printf("=== EM_JS: funciones JavaScript desde C ===\n\n");

  // Usar las funciones JS como si fueran funciones C normales
  int hora = obtener_hora();
  int min = obtener_minutos();
  printf("Hora actual: %02d:%02d\n\n", hora, min);

  // Random en rango
  printf("Numeros aleatorios (1-100):\n");
  for (int i = 0; i < 5; i++) {
    double r = js_random_rango(1.0, 100.0);
    printf("  %.2f\n", r);
  }

  // Logging via consola JS
  js_log("Este mensaje va a console.log del navegador");
  js_log("Cada js_log() llama a una funcion JavaScript");

  // Crear botones en el DOM
  printf("\nCreando botones en el DOM...\n");
  js_crear_boton("Boton Rojo", "#e74c3c");
  js_crear_boton("Boton Azul", "#3498db");
  js_crear_boton("Boton Verde", "#2ecc71");

  printf("\nLas funciones EM_JS se llaman como funciones C normales,\n");
  printf("pero ejecutan codigo JavaScript en el navegador.\n");

  return 0;
}
