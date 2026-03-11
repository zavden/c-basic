#include <stdio.h>

int main() {
  // "Casting" = convertir un valor de un tipo a otro.
  // En Python: int("42"), float(3), str(42)
  // En C:     (float)3, (int)3.99

  printf("=== Casting implicito (automatico) ===\n");
  // C convierte automáticamente cuando asignas un tipo a otro
  int entero = 42;
  double decimal = entero;  // int -> double: sin pérdida
  printf("int %d -> double %f (sin perdida)\n", entero, decimal);

  double pi = 3.99;
  int truncado = pi;  // double -> int: PIERDE la parte decimal (trunca, no redondea)
  printf("double %.2f -> int %d (trunca, NO redondea)\n", pi, truncado);

  printf("\n=== Casting explicito (manual) ===\n");
  // Pones el tipo destino entre paréntesis antes del valor
  int a = 7;
  int b = 2;

  // Sin cast: división entera
  printf("7 / 2          = %d (division entera)\n", a / b);

  // Con cast: forzamos que al menos un operando sea float
  printf("(float)7 / 2   = %.2f (forzamos resultado decimal)\n", (float)a / b);

  printf("\n=== Peligros del casting ===\n");
  // Overflow: el valor no cabe en el tipo destino
  int grande = 300;
  char pequeno = (char)grande;  // char solo guarda -128 a 127
  printf("int 300 -> char = %d (overflow: el valor se desborda)\n", pequeno);

  // Pérdida de precisión
  float f = 1.23456789f;
  int i = (int)f;
  printf("float %.8f -> int = %d (se pierde todo lo decimal)\n", f, i);

  // Casting útil: forzar división decimal en fórmulas
  printf("\n=== Uso practico: formulas ===\n");
  int aciertos = 7;
  int total = 10;
  printf("Porcentaje (sin cast):  %d%%\n", (aciertos / total) * 100);  // 0%!
  printf("Porcentaje (con cast):  %.1f%%\n",
         ((float)aciertos / total) * 100);  // 70.0%

  return 0;
}
