// RETO 01: Exportar una calculadora C a JavaScript
//
// Tu tarea:
// 1. Implementar las 4 funciones marcadas con TODO
// 2. Usar EMSCRIPTEN_KEEPALIVE para exportarlas
// 3. Compilar:
//    emcc 01_exportar_calculadora.c -o 01.html \
//      -s EXPORTED_RUNTIME_METHODS="['ccall','cwrap']" \
//      -s NO_EXIT_RUNTIME=1
// 4. Abrir en el navegador y probar desde la consola (F12):
//    Module.ccall('calc_sumar', 'number', ['number','number'], [10, 20])
//    Module.ccall('calc_restar', 'number', ['number','number'], [50, 17])
//    Module.ccall('calc_multiplicar', 'number', ['number','number'], [6, 7])
//    Module.ccall('calc_dividir', 'number', ['number','number'], [22, 7])
// 5. Crear un cwrap para cada función y usarla múltiples veces
//
// BONUS: Implementar calc_potencia(base, exp) y calc_modulo(a, b)
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <emscripten.h>

// TODO: Implementar sumar (retorna a + b)
EMSCRIPTEN_KEEPALIVE
double calc_sumar(double a, double b) {
  // TODO
  return 0;
}

// TODO: Implementar restar (retorna a - b)
EMSCRIPTEN_KEEPALIVE
double calc_restar(double a, double b) {
  // TODO
  return 0;
}

// TODO: Implementar multiplicar (retorna a * b)
EMSCRIPTEN_KEEPALIVE
double calc_multiplicar(double a, double b) {
  // TODO
  return 0;
}

// TODO: Implementar dividir (retorna a / b, manejar b == 0)
EMSCRIPTEN_KEEPALIVE
double calc_dividir(double a, double b) {
  // TODO: retornar 0 si b es 0, o NaN, o lo que prefieras
  return 0;
}

// BONUS: Implementar potencia
// EMSCRIPTEN_KEEPALIVE
// double calc_potencia(double base, int exp) { ... }

// BONUS: Implementar módulo
// EMSCRIPTEN_KEEPALIVE
// int calc_modulo(int a, int b) { ... }

int main() {
  printf("=== Calculadora exportada a JavaScript ===\n\n");
  printf("Implementa las funciones y pruebalas desde la consola.\n\n");

  // Test local
  printf("Tests locales:\n");
  printf("  sumar(3, 7) = %.1f\n", calc_sumar(3, 7));
  printf("  restar(10, 4) = %.1f\n", calc_restar(10, 4));
  printf("  multiplicar(6, 7) = %.1f\n", calc_multiplicar(6, 7));
  printf("  dividir(22, 7) = %.4f\n", calc_dividir(22, 7));
  printf("  dividir(10, 0) = %.1f\n", calc_dividir(10, 0));

  return 0;
}

// TODO: Responde aquí:
// 1. ¿Qué pasa si llamas Module._calc_sumar(3, 7) directamente? ___
// 2. ¿Qué diferencia hay entre ccall y _funcion() para doubles? ___
// 3. ¿Cómo creaste el cwrap? Pega el código: ___
