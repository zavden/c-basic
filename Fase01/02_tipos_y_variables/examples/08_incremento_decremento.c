#include <stdio.h>

int main() {
  // ++ y -- son operadores que NO existen en Python.
  // Son atajos para sumar o restar 1.

  int x = 10;
  printf("Valor inicial: x = %d\n\n", x);

  x++;
  printf("Despues de x++: x = %d\n", x); // 11

  x--;
  printf("Despues de x--: x = %d\n", x); // 10

  // Operadores de asignación compuesta (estos SÍ existen en Python)
  x += 5;
  printf("\nDespues de x += 5: x = %d\n", x); // 15
  x -= 3;
  printf("Despues de x -= 3: x = %d\n", x);   // 12
  x *= 2;
  printf("Despues de x *= 2: x = %d\n", x);   // 24
  x /= 4;
  printf("Despues de x /= 4: x = %d\n", x);   // 6

  // Pre-incremento vs Post-incremento (la trampa)
  printf("\n--- Pre (++x) vs Post (x++) ---\n");
  int a = 5;
  int b = a++;  // b recibe 5 (valor ANTES del incremento), luego a sube a 6
  printf("a++ -> b = %d, a = %d\n", b, a);

  int c = 5;
  int d = ++c;  // c sube a 6 primero, luego d recibe 6
  printf("++c -> d = %d, c = %d\n", d, c);

  return 0;
}
