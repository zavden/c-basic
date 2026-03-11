#include <stdio.h>

// Practicar breakpoints en un bucle.
// Sesión sugerida:
//   (gdb) break 20              ← breakpoint dentro del for
//   (gdb) run
//   (gdb) print i
//   (gdb) print suma
//   (gdb) continue              ← ir a la siguiente iteración
//   (gdb) continue              ← y la siguiente...
//   (gdb) break 20 if i == 7    ← breakpoint condicional (o agregar condición)
//   (gdb) delete 1              ← eliminar el breakpoint anterior
//   (gdb) run
//   (gdb) print i               ← debería ser 7

int main() {
  int suma = 0;

  for (int i = 0; i < 10; i++) {
    suma += i * i;
    printf("i=%d, i^2=%d, suma=%d\n", i, i * i, suma);
  }

  printf("\nSuma total de cuadrados: %d\n", suma);

  // Segunda parte: bucle anidado
  printf("\nTabla de multiplicar:\n");
  for (int fila = 1; fila <= 3; fila++) {
    for (int col = 1; col <= 3; col++) {
      printf("%4d", fila * col);
    }
    printf("\n");
  }

  return 0;
}
