#include <stdio.h>

// Primer programa para practicar GDB.
// Compilar: gcc -g -O0 -Wall -Wextra -std=c11 01_primer_gdb.c -o 01_primer_gdb
// Depurar:  gdb ./01_primer_gdb
//
// Sesión sugerida:
//   (gdb) break main
//   (gdb) run
//   (gdb) next          ← avanzar línea por línea
//   (gdb) print x       ← ver valor de x
//   (gdb) print y
//   (gdb) next
//   (gdb) print suma
//   (gdb) continue
//   (gdb) quit

int main() {
  int x = 10;
  int y = 20;
  int suma = x + y;

  printf("x = %d\n", x);
  printf("y = %d\n", y);
  printf("suma = %d\n", suma);

  int producto = x * y;
  printf("producto = %d\n", producto);

  float division = (float)x / (float)y;
  printf("division = %.2f\n", division);

  return 0;
}
