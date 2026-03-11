// RETO 04: Procesador de strings C ↔ JavaScript
//
// Tu tarea:
// 1. Implementar las funciones de procesamiento de strings
// 2. Compilar:
//    emcc 04_string_procesador.c -o 04.html \
//      -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap','UTF8ToString','stringToUTF8','lengthBytesUTF8']" \
//      -s NO_EXIT_RUNTIME=1
// 3. Probar desde la consola (F12):
//    Module.ccall('cifrar_cesar', 'string', ['string','number'], ['HOLA', 3])
//    → debe retornar "KROD"
//    Module.ccall('descifrar_cesar', 'string', ['string','number'], ['KROD', 3])
//    → debe retornar "HOLA"
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <string.h>
#include <emscripten.h>

// TODO: Cifrado César - desplazar cada letra 'desplazamiento' posiciones
// Solo letras A-Z y a-z. Otros caracteres no se modifican.
// Ejemplo: cifrar_cesar("HOLA", 3) → "KROD"
EMSCRIPTEN_KEEPALIVE
const char* cifrar_cesar(const char *texto, int desplazamiento) {
  static char buffer[500];
  // TODO: implementar
  // Hint: para mayúsculas: c = 'A' + (c - 'A' + desplazamiento) % 26
  strncpy(buffer, texto, sizeof(buffer) - 1);
  buffer[sizeof(buffer) - 1] = '\0';
  return buffer;
}

// TODO: Descifrado César - inverso del cifrado
EMSCRIPTEN_KEEPALIVE
const char* descifrar_cesar(const char *texto, int desplazamiento) {
  static char buffer[500];
  // TODO: implementar (hint: cifrar con -desplazamiento)
  strncpy(buffer, texto, sizeof(buffer) - 1);
  buffer[sizeof(buffer) - 1] = '\0';
  return buffer;
}

// TODO: Contar palabras (separadas por espacios)
EMSCRIPTEN_KEEPALIVE
int contar_palabras(const char *texto) {
  // TODO: contar cuántas palabras hay separadas por espacios
  // "hola mundo cruel" → 3
  return 0;
}

// TODO: Extraer palabra N (0-indexed)
// Ejemplo: extraer_palabra("hola mundo cruel", 1) → "mundo"
EMSCRIPTEN_KEEPALIVE
const char* extraer_palabra(const char *texto, int n) {
  static char buffer[100];
  buffer[0] = '\0';
  // TODO: implementar
  return buffer;
}

// TODO: Verificar si es palíndromo (ignorar espacios y mayúsculas)
// "Anita lava la tina" → 1 (true)
EMSCRIPTEN_KEEPALIVE
int es_palindromo(const char *texto) {
  // TODO: implementar
  return 0;
}

int main() {
  printf("=== Procesador de strings C <-> JS ===\n\n");

  // Tests locales
  printf("--- Cifrado Cesar ---\n");
  printf("  cifrar('HOLA', 3) = \"%s\"\n", cifrar_cesar("HOLA", 3));
  printf("  descifrar('KROD', 3) = \"%s\"\n", descifrar_cesar("KROD", 3));
  printf("  cifrar('abc xyz', 1) = \"%s\"\n", cifrar_cesar("abc xyz", 1));

  printf("\n--- Palabras ---\n");
  printf("  contar('hola mundo cruel') = %d\n", contar_palabras("hola mundo cruel"));
  printf("  extraer('hola mundo cruel', 1) = \"%s\"\n", extraer_palabra("hola mundo cruel", 1));

  printf("\n--- Palindromo ---\n");
  printf("  es_palindromo('aba') = %d\n", es_palindromo("aba"));
  printf("  es_palindromo('hola') = %d\n", es_palindromo("hola"));

  printf("\nDesde la consola (F12):\n");
  printf("  Module.ccall('cifrar_cesar','string',['string','number'],['SECRETO',5])\n");

  return 0;
}

// TODO: Responde aquí:
// 1. ¿Por qué usamos static char buffer[] en las funciones que retornan string? ___
// 2. ¿Qué tipo de retorno se usa en ccall para strings? ___
// 3. ¿Qué pasa si el string retornado es más largo que el buffer? ___
