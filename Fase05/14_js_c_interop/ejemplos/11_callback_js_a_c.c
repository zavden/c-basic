#include <stdio.h>
#include <emscripten.h>

// Callbacks: JavaScript llama a C en respuesta a eventos.
//
// Compilar:
//   emcc 11_callback_js_a_c.c -o 11.html \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//     -s NO_EXIT_RUNTIME=1
//
// En la página, los botones creados con EM_ASM llaman a funciones C
// cuando el usuario hace click.

EMSCRIPTEN_KEEPALIVE
int contador = 0;

EMSCRIPTEN_KEEPALIVE
void incrementar() {
  contador++;
  printf("Contador: %d\n", contador);
  // Actualizar el DOM desde C
  EM_ASM({
    var el = document.getElementById('contador');
    if (el) el.textContent = 'Contador: ' + $0;
  }, contador);
}

EMSCRIPTEN_KEEPALIVE
void decrementar() {
  contador--;
  printf("Contador: %d\n", contador);
  EM_ASM({
    var el = document.getElementById('contador');
    if (el) el.textContent = 'Contador: ' + $0;
  }, contador);
}

EMSCRIPTEN_KEEPALIVE
void resetear() {
  contador = 0;
  printf("Contador reseteado a 0\n");
  EM_ASM({
    var el = document.getElementById('contador');
    if (el) el.textContent = 'Contador: 0';
  });
}

EMSCRIPTEN_KEEPALIVE
int obtener_contador() {
  return contador;
}

int main() {
  printf("=== Callbacks: JS → C ===\n\n");

  // Crear UI en el DOM con botones que llaman a funciones C
  EM_ASM({
    var container = document.createElement('div');
    container.style.cssText = 'margin:20px;padding:20px;background:#1a1a2e;border-radius:12px;text-align:center;font-family:sans-serif;';

    var titulo = document.createElement('h2');
    titulo.textContent = 'Contador C + JS';
    titulo.style.color = '#00d4ff';
    container.appendChild(titulo);

    var display = document.createElement('div');
    display.id = 'contador';
    display.textContent = 'Contador: 0';
    display.style.cssText = 'font-size:32px;color:white;margin:20px 0;';
    container.appendChild(display);

    var btnStyle = 'padding:12px 24px;margin:8px;border:none;border-radius:6px;color:white;font-size:16px;cursor:pointer;';

    var btnInc = document.createElement('button');
    btnInc.textContent = '+';
    btnInc.style.cssText = btnStyle + 'background:#2ecc71;';
    btnInc.onclick = function() { Module._incrementar(); };
    container.appendChild(btnInc);

    var btnDec = document.createElement('button');
    btnDec.textContent = '-';
    btnDec.style.cssText = btnStyle + 'background:#e74c3c;';
    btnDec.onclick = function() { Module._decrementar(); };
    container.appendChild(btnDec);

    var btnReset = document.createElement('button');
    btnReset.textContent = 'Reset';
    btnReset.style.cssText = btnStyle + 'background:#3498db;';
    btnReset.onclick = function() { Module._resetear(); };
    container.appendChild(btnReset);

    document.body.appendChild(container);
  });

  printf("UI creada. Usa los botones para llamar funciones C.\n");
  printf("Cada click ejecuta codigo C que actualiza el DOM.\n");

  return 0;
}
