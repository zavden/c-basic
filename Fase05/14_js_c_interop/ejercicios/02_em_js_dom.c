// RETO 02: Manipular el DOM desde C con EM_JS
//
// Tu tarea:
// 1. Implementar las funciones EM_JS marcadas con TODO
// 2. Compilar:
//    emcc 02_em_js_dom.c -o 02.html -s NO_EXIT_RUNTIME=1
// 3. La página debe mostrar:
//    - Un título con tu nombre
//    - Una lista de 5 lenguajes de programación
//    - Un botón que al hacer click muestra una alerta
//    - Un párrafo con la hora actual
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <emscripten.h>

// TODO: Implementar - crear un elemento <h1> con el texto dado
EM_JS(void, crear_titulo, (const char *texto), {
  // TODO: crear un <h1>, ponerle el texto, añadirlo a document.body
  // Hint: document.createElement('h1'), el.textContent = UTF8ToString(texto)
});

// TODO: Implementar - crear una lista <ul> con los items dados
// Esta función ya está implementada como ejemplo.
// Crea un <ul> y añade un <li> con el texto.
EM_JS(void, crear_lista_item, (const char *texto), {
  var ul = document.getElementById('mi-lista');
  if (!ul) {
    ul = document.createElement('ul');
    ul.id = 'mi-lista';
    ul.style.cssText = 'list-style:none;padding:0;';
    document.body.appendChild(ul);
  }
  var li = document.createElement('li');
  li.textContent = UTF8ToString(texto);
  li.style.cssText = 'padding:4px 0;color:#00d4ff;';
  ul.appendChild(li);
});

// TODO: Implementar - crear un botón que muestra una alerta al hacer click
EM_JS(void, crear_boton_alerta, (const char *texto_boton, const char *texto_alerta), {
  // TODO: crear un <button>, ponerle onclick que haga alert()
  // Hint: btn.onclick = function() { alert(UTF8ToString(...)); };
});

// TODO: Implementar - crear un párrafo con la hora actual
EM_JS(void, mostrar_hora, (), {
  // TODO: crear un <p> con new Date().toLocaleTimeString()
});

// TODO: Implementar - cambiar el color de fondo de la página
EM_JS(void, cambiar_fondo, (const char *color), {
  // TODO: document.body.style.backgroundColor = UTF8ToString(color)
});

int main() {
  printf("=== DOM desde C con EM_JS ===\n\n");

  // Cambiar fondo
  cambiar_fondo("#1a1a2e");

  // Crear título
  crear_titulo("Mi pagina desde C");

  // Crear lista de lenguajes
  printf("Creando lista de lenguajes...\n");
  const char *lenguajes[] = {"C", "JavaScript", "Rust", "Python", "Go"};
  for (int i = 0; i < 5; i++) {
    crear_lista_item(lenguajes[i]);
    printf("  Añadido: %s\n", lenguajes[i]);
  }

  // Crear botón
  crear_boton_alerta("Click aqui!", "Hola desde C!");

  // Mostrar hora
  mostrar_hora();

  printf("\nUI creada completamente desde C.\n");
  return 0;
}

// TODO: Responde aquí:
// 1. ¿Qué función usas para convertir char* a string JS? ___
// 2. ¿EM_JS necesita flags especiales de compilación? ___
// 3. ¿Podrías hacer lo mismo con EM_ASM? ¿Qué ventajas tiene EM_JS? ___
