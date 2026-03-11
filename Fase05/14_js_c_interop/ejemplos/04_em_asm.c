#include <stdio.h>
#include <emscripten.h>

// EM_ASM: ejecutar JavaScript inline desde C.
//
// Compilar:
//   emcc 04_em_asm.c -o 04.html
//
// El código JavaScript se ejecuta directamente en el navegador.
// EM_ASM es para código corto. Para funciones reutilizables, usar EM_JS.

int main() {
  printf("=== EM_ASM: JavaScript inline ===\n\n");

  // 1. EM_ASM sin parámetros ni retorno
  printf("1. alert desde C:\n");
  EM_ASM(
    console.log('Hola desde EM_ASM! (esto va a console.log del navegador)');
  );

  // 2. EM_ASM_INT: retorna un entero
  printf("2. Leer datos del navegador:\n");
  int ancho = EM_ASM_INT(
    return window.innerWidth || 0;
  );
  int alto = EM_ASM_INT(
    return window.innerHeight || 0;
  );
  printf("   Ventana: %d x %d px\n", ancho, alto);

  // 3. EM_ASM_DOUBLE: retorna un double
  printf("3. Math.random desde JS:\n");
  for (int i = 0; i < 5; i++) {
    double r = EM_ASM_DOUBLE(
      return Math.random();
    );
    printf("   random[%d] = %.6f\n", i, r);
  }

  // 4. Con parámetros ($0, $1, ...)
  printf("4. Pasar parametros a JS:\n");
  int x = 42, y = 58;
  int suma = EM_ASM_INT({
    console.log('C dice: ' + $0 + ' + ' + $1);
    return $0 + $1;
  }, x, y);
  printf("   %d + %d = %d (calculado en JS)\n", x, y, suma);

  // 5. Manipular el DOM
  printf("5. Escribir en el DOM:\n");
  EM_ASM({
    var el = document.createElement('div');
    el.style.cssText = 'background:#2d2d2d;color:#00ff88;padding:16px;margin:10px;border-radius:8px;font-family:monospace;font-size:16px;';
    el.textContent = 'Este div fue creado desde C con EM_ASM!';
    document.body.appendChild(el);
  });
  printf("   Div creado en el DOM.\n");

  // 6. Timestamp
  double timestamp = EM_ASM_DOUBLE(
    return Date.now();
  );
  printf("\n6. Timestamp: %.0f ms\n", timestamp);

  printf("\nTodo el JavaScript se ejecuto desde codigo C.\n");
  return 0;
}
