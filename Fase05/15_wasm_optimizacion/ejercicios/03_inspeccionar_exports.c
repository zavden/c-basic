// RETO 03: Inspeccionar un .wasm con wasm-objdump
//
// Tu tarea:
// 1. Compilar este programa:
//    emcc 03_inspeccionar_exports.c -o build/03.html -Os -lm \
//      -s EXPORTED_RUNTIME_METHODS="['ccall']" -s NO_EXIT_RUNTIME=1
//
// 2. Inspeccionar el .wasm generado:
//    wasm-objdump -h build/03.wasm        ← secciones
//    wasm-objdump -x build/03.wasm        ← detalles (exports, imports)
//
// 3. Responder las preguntas:
//    a) ¿Cuántas funciones se exportan?
//    b) ¿Cuáles son sus nombres?
//    c) ¿Cuántas funciones se importan (del runtime JS)?
//    d) ¿Cuánta memoria se define?
//
// 4. Convertir a WAT y examinar:
//    wasm2wat build/03.wasm -o build/03.wat
//    head -50 build/03.wat
//    ¿Puedes identificar la función 'sumar' en el WAT?
//
// 5. (Opcional) Usar wasm-opt para optimizar aún más:
//    wasm-opt -Os build/03.wasm -o build/03_opt.wasm
//    ls -lh build/03.wasm build/03_opt.wasm
//
// PREGUNTAS (responde al final del archivo):

#include <stdio.h>
#include <math.h>
#include <emscripten.h>

EMSCRIPTEN_KEEPALIVE
int sumar(int a, int b) {
  return a + b;
}

EMSCRIPTEN_KEEPALIVE
double hipotenusa(double a, double b) {
  return sqrt(a * a + b * b);
}

EMSCRIPTEN_KEEPALIVE
int collatz(int n) {
  int pasos = 0;
  while (n != 1) {
    if (n % 2 == 0)
      n /= 2;
    else
      n = 3 * n + 1;
    pasos++;
  }
  return pasos;
}

EMSCRIPTEN_KEEPALIVE
double serie_pi(int terminos) {
  double pi = 0.0;
  for (int k = 0; k < terminos; k++) {
    double term = (k % 2 == 0 ? 1.0 : -1.0) / (2.0 * k + 1.0);
    pi += term;
  }
  return pi * 4.0;
}

int main() {
  printf("=== Inspeccionar .wasm ===\n\n");

  printf("Funciones exportadas:\n");
  printf("  sumar(3, 7) = %d\n", sumar(3, 7));
  printf("  hipotenusa(3, 4) = %.1f\n", hipotenusa(3, 4));
  printf("  collatz(27) = %d pasos\n", collatz(27));
  printf("  serie_pi(10000) = %.10f\n\n", serie_pi(10000));

  printf("Secuencia de Collatz para n=27:\n  27");
  int n = 27;
  while (n != 1) {
    n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
    printf(" → %d", n);
  }
  printf("\n\n");

  printf("Usa wasm-objdump y wasm2wat para inspeccionar build/03.wasm\n");

  return 0;
}

// TODO: Responde aquí:
// 1. ¿Cuántas funciones se exportan? ___
// 2. Nombres de las funciones exportadas: ___
// 3. ¿Cuántas funciones se importan? ___
// 4. ¿Cuánta memoria se define (en páginas de 64KB)? ___
// 5. ¿Pudiste encontrar 'sumar' en el WAT? ¿Cómo se ve? ___
// 6. ¿Cuánto redujo wasm-opt? ___
