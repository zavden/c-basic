#include <stdio.h>
#include <string.h>
#include <emscripten.h>

// Pasar strings entre C y JavaScript.
//
// Compilar:
//   emcc 06_strings_interop.c -o 06.html \
//     -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap','UTF8ToString','stringToUTF8','lengthBytesUTF8']" \
//     -s NO_EXIT_RUNTIME=1

// C → JS: retornar un string
EMSCRIPTEN_KEEPALIVE
const char* saludar(const char *nombre) {
  static char buffer[200];
  snprintf(buffer, sizeof(buffer), "Hola, %s! Bienvenido a WebAssembly.", nombre);
  return buffer;
}

// C → JS: retornar un string formateado
EMSCRIPTEN_KEEPALIVE
const char* formatear_numero(double valor, int decimales) {
  static char buffer[50];
  char fmt[10];
  snprintf(fmt, sizeof(fmt), "%%.%df", decimales);
  snprintf(buffer, sizeof(buffer), fmt, valor);
  return buffer;
}

// JS → C: recibir y procesar un string
EMSCRIPTEN_KEEPALIVE
int contar_vocales(const char *texto) {
  int count = 0;
  for (int i = 0; texto[i] != '\0'; i++) {
    char c = texto[i];
    if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
        c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U') {
      count++;
    }
  }
  return count;
}

// JS → C: transformar string (a mayúsculas)
EMSCRIPTEN_KEEPALIVE
const char* a_mayusculas(const char *texto) {
  static char buffer[500];
  int i;
  for (i = 0; texto[i] != '\0' && i < 499; i++) {
    char c = texto[i];
    if (c >= 'a' && c <= 'z') {
      buffer[i] = c - 32;
    } else {
      buffer[i] = c;
    }
  }
  buffer[i] = '\0';
  return buffer;
}

// Invertir string
EMSCRIPTEN_KEEPALIVE
const char* invertir_string(const char *texto) {
  static char buffer[500];
  int len = (int)strlen(texto);
  if (len > 499) len = 499;
  for (int i = 0; i < len; i++) {
    buffer[i] = texto[len - 1 - i];
  }
  buffer[len] = '\0';
  return buffer;
}

int main() {
  printf("=== Strings: C <-> JavaScript ===\n\n");

  printf("Funciones exportadas:\n\n");

  printf("--- C retorna string ---\n");
  printf("  saludar('Debora') = \"%s\"\n", saludar("Debora"));
  printf("  formatear_numero(3.14159, 2) = \"%s\"\n", formatear_numero(3.14159, 2));

  printf("\n--- JS pasa string a C ---\n");
  printf("  contar_vocales('WebAssembly') = %d\n", contar_vocales("WebAssembly"));

  printf("\n--- C transforma string ---\n");
  printf("  a_mayusculas('hola mundo') = \"%s\"\n", a_mayusculas("hola mundo"));
  printf("  invertir_string('abcde') = \"%s\"\n", invertir_string("abcde"));

  printf("\nDesde la consola (F12):\n");
  printf("  Module.ccall('saludar', 'string', ['string'], ['WebAssembly'])\n");
  printf("  Module.ccall('contar_vocales', 'number', ['string'], ['Hola Mundo'])\n");
  printf("  Module.ccall('a_mayusculas', 'string', ['string'], ['hola wasm'])\n");

  return 0;
}
