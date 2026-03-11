#include <stdio.h>
#include <math.h>
#include <emscripten.h>

// Manipular el DOM del navegador desde código C.
//
// Compilar:
//   emcc 12_dom_desde_c.c -o 12.html -s NO_EXIT_RUNTIME=1 -lm
//
// El programa crea elementos HTML dinámicamente desde C
// usando EM_JS para llamar a funciones del DOM.

EM_JS(void, dom_crear_div, (const char *id, const char *estilo), {
  var el = document.createElement('div');
  el.id = UTF8ToString(id);
  el.style.cssText = UTF8ToString(estilo);
  document.body.appendChild(el);
});

EM_JS(void, dom_set_texto, (const char *id, const char *texto), {
  var el = document.getElementById(UTF8ToString(id));
  if (el) el.textContent = UTF8ToString(texto);
});

EM_JS(void, dom_set_html, (const char *id, const char *html), {
  var el = document.getElementById(UTF8ToString(id));
  if (el) el.innerHTML = UTF8ToString(html);
});

EM_JS(void, dom_set_color, (const char *id, const char *color), {
  var el = document.getElementById(UTF8ToString(id));
  if (el) el.style.color = UTF8ToString(color);
});

// Generar tabla HTML desde C
void generar_tabla_cuadrados(int n) {
  char html[4096];
  int pos = 0;

  pos += snprintf(html + pos, sizeof(html) - (size_t)pos,
    "<table style='border-collapse:collapse;width:100%%'>"
    "<tr style='background:#2d3436'>"
    "<th style='padding:8px;border:1px solid #555'>n</th>"
    "<th style='padding:8px;border:1px solid #555'>n²</th>"
    "<th style='padding:8px;border:1px solid #555'>√n</th>"
    "</tr>");

  for (int i = 1; i <= n && pos < 3800; i++) {
    const char *bg = (i % 2 == 0) ? "#1a1a2e" : "#16213e";
    pos += snprintf(html + pos, sizeof(html) - (size_t)pos,
      "<tr style='background:%s'>"
      "<td style='padding:6px 12px;border:1px solid #555;text-align:center'>%d</td>"
      "<td style='padding:6px 12px;border:1px solid #555;text-align:center'>%d</td>"
      "<td style='padding:6px 12px;border:1px solid #555;text-align:center'>%.4f</td>"
      "</tr>", bg, i, i * i, sqrt((double)i));
  }

  pos += snprintf(html + pos, sizeof(html) - (size_t)pos, "</table>");
  dom_set_html("tabla", html);
}

int main() {
  printf("=== DOM desde C ===\n\n");

  // Crear contenedor principal
  dom_crear_div("container",
    "margin:20px;padding:20px;background:#0f3460;"
    "border-radius:12px;font-family:'Courier New',monospace;color:white;");

  // Título
  dom_crear_div("titulo",
    "font-size:24px;font-weight:bold;color:#00d4ff;margin-bottom:16px;");
  dom_set_texto("titulo", "Tabla generada desde C");

  // Div para la tabla
  dom_crear_div("tabla",
    "font-size:14px;");

  // Generar tabla HTML desde C
  generar_tabla_cuadrados(12);

  // Nota al pie
  dom_crear_div("nota",
    "margin-top:12px;font-size:12px;color:#888;");
  dom_set_texto("nota", "Esta tabla fue generada completamente desde codigo C.");

  printf("Tabla HTML generada y mostrada en el DOM.\n");
  printf("Todo desde codigo C usando EM_JS.\n");

  return 0;
}
