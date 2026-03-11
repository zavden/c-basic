#include <stdio.h>

// Practicar backtrace con pila profunda.
// Sesión sugerida:
//   (gdb) run
//   → SEGFAULT por recursión sin fin
//   (gdb) bt                ← ver la pila (¡miles de frames!)
//   (gdb) bt 10             ← ver solo los 10 más recientes
//   (gdb) frame 0           ← ir al frame del crash
//   (gdb) print n
//   (gdb) frame 5
//   (gdb) print n

// Función recursiva correcta
long factorial(int n) {
  if (n <= 1) return 1;
  return n * factorial(n - 1);
}

// Función recursiva con BUG: caso base incorrecto
long factorial_buggy(int n) {
  // BUG: falta caso base para n <= 1
  // Cuando n llega a 0, sigue llamando con -1, -2, ... → stack overflow
  return n * factorial_buggy(n - 1);
}

// Fibonacci recursivo (lento pero bueno para bt)
int fibonacci(int n) {
  if (n <= 0) return 0;
  if (n == 1) return 1;
  return fibonacci(n - 1) + fibonacci(n - 2);
}

// Funciones que se llaman entre sí (pila profunda controlada)
void nivel_d(int x) {
  printf("  nivel_d(%d)\n", x);
  // breakpoint aquí y luego bt para ver la cadena completa
}

void nivel_c(int x) {
  nivel_d(x * 2);
}

void nivel_b(int x) {
  nivel_c(x + 5);
}

void nivel_a(int x) {
  nivel_b(x + 10);
}

int main() {
  printf("=== Backtrace profundo ===\n\n");

  // 1. Pila controlada: 4 niveles
  printf("--- Cadena de llamadas ---\n");
  nivel_a(1);
  // En GDB: bt mostrará: nivel_d → nivel_c → nivel_b → nivel_a → main

  // 2. Recursión correcta
  printf("\n--- Factorial ---\n");
  for (int i = 1; i <= 10; i++) {
    printf("  %d! = %ld\n", i, factorial(i));
  }

  // 3. Fibonacci (bt interesante por las bifurcaciones)
  printf("\n--- Fibonacci ---\n");
  // break fibonacci if n == 5 → ver cuántas veces se llama
  for (int i = 0; i <= 10; i++) {
    printf("  fib(%d) = %d\n", i, fibonacci(i));
  }

  // 4. DESCOMENTAR para provocar stack overflow:
  // printf("\n--- Factorial buggy (CRASH) ---\n");
  // printf("%ld\n", factorial_buggy(5));

  return 0;
}

// NOTA: Para ver el stack overflow, descomentar las líneas del factorial_buggy.
// En GDB: bt mostrará miles de frames de factorial_buggy con n negativo.
