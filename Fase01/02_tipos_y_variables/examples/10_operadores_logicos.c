#include <stdio.h>

int main() {
  // En Python: and, or, not
  // En C:      &&,  ||, !

  int edad = 20;
  int tiene_id = 1;    // En C, 1 = verdadero, 0 = falso
  int es_vip = 0;

  printf("edad = %d, tiene_id = %d, es_vip = %d\n\n", edad, tiene_id, es_vip);

  // AND lógico: ambos deben ser verdaderos
  printf("edad >= 18 && tiene_id  -> %d\n", edad >= 18 && tiene_id);   // 1
  printf("edad >= 18 && es_vip    -> %d\n", edad >= 18 && es_vip);     // 0

  // OR lógico: al menos uno debe ser verdadero
  printf("tiene_id || es_vip      -> %d\n", tiene_id || es_vip);       // 1
  printf("es_vip || 0             -> %d\n", es_vip || 0);              // 0

  // NOT lógico: invierte el valor
  printf("!tiene_id               -> %d\n", !tiene_id);               // 0
  printf("!es_vip                 -> %d\n", !es_vip);                  // 1

  // En C, CUALQUIER valor distinto de 0 es verdadero
  printf("\n--- Verdad en C = distinto de cero ---\n");
  printf("!0   = %d (0 es falso, negarlo da verdadero)\n", !0);
  printf("!1   = %d\n", !1);
  printf("!42  = %d (42 es verdadero, negarlo da falso)\n", !42);
  printf("!-3  = %d (-3 es verdadero, negarlo da falso)\n", !-3);

  return 0;
}
