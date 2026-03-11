// RETO 02: Usar GDB para encontrar un bug lógico
//
// Este programa NO crashea, pero da RESULTADOS INCORRECTOS.
// Tu tarea:
// 1. Compilar con -g -O0
// 2. Ejecutar sin GDB para ver los resultados incorrectos
// 3. Abrir en GDB, poner breakpoints en las funciones sospechosas
// 4. Usar step/next/print para seguir el flujo y encontrar dónde diverge
// 5. Corregir los bugs (hay 3)
//
// PISTAS:
// - Compara el valor que esperas con el que print muestra
// - Usa display para seguir variables en bucles
// - Los errores están en la lógica, no en la sintaxis

#include <stdio.h>

// Devuelve 1 si n es primo, 0 si no
int es_primo(int n) {
  if (n < 2) return 0;
  for (int i = 2; i < n; i++) {  // Funciona pero es lento (no es el bug)
    if (n % i == 0) return 0;
  }
  return 1;
}

// Cuenta cuántos primos hay entre 1 y limite (inclusive)
int contar_primos(int limite) {
  int count = 0;
  for (int i = 1; i <= limite; i++) {  // BUG 1: empieza en 1, pero 1 no es primo
    if (es_primo(i)) {                  // (es_primo(1) retorna 0, así que no afecta
      count++;                          //  el conteo... o sí? Verificar)
    }
  }
  return count;
}

// Suma los primeros n primos
long suma_primos(int n) {
  long suma = 0;
  int count = 0;
  int num = 2;
  while (count <= n) {  // BUG 2: <= debería ser <, suma un primo de más
    if (es_primo(num)) {
      suma += num;
      count++;
    }
    num++;
  }
  return suma;
}

// Encuentra el n-ésimo primo (1-indexado: primo #1 = 2, #2 = 3, etc.)
int nesimo_primo(int n) {
  int count = 0;
  int num = 1;  // BUG 3: debería empezar en 2
  while (count < n) {
    num++;
    if (es_primo(num)) {
      count++;
    }
  }
  return num;
}

int main() {
  printf("=== Bug logico: primos ===\n\n");

  // Test 1: contar primos hasta 20
  // Primos: 2,3,5,7,11,13,17,19 = 8 primos
  int primos_20 = contar_primos(20);
  printf("Primos hasta 20: %d (esperado: 8) %s\n",
         primos_20, primos_20 == 8 ? "OK" : "*** ERROR ***");

  // Test 2: suma de primeros 5 primos
  // 2+3+5+7+11 = 28
  long suma_5 = suma_primos(5);
  printf("Suma primeros 5 primos: %ld (esperado: 28) %s\n",
         suma_5, suma_5 == 28 ? "OK" : "*** ERROR ***");

  // Test 3: el 6to primo
  // 2,3,5,7,11,13 → el 6to es 13
  int sexto = nesimo_primo(6);
  printf("6to primo: %d (esperado: 13) %s\n",
         sexto, sexto == 13 ? "OK" : "*** ERROR ***");

  // Test 4: el 10mo primo
  // 2,3,5,7,11,13,17,19,23,29 → el 10mo es 29
  int decimo = nesimo_primo(10);
  printf("10mo primo: %d (esperado: 29) %s\n",
         decimo, decimo == 29 ? "OK" : "*** ERROR ***");

  return 0;
}

// TODO: Después de depurar, escribe las correcciones:
// Bug 1: ___
// Bug 2: ___
// Bug 3: ___
