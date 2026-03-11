#include <stdio.h>

int main() {
  // Operadores bit a bit: trabajan con cada bit INDIVIDUAL del número.
  // & (AND), | (OR), ^ (XOR), ~ (NOT)
  // MUY usados en WebGPU para combinar y verificar flags de configuración.

  unsigned char a = 5;  // Binario: 0000 0101
  unsigned char b = 3;  // Binario: 0000 0011

  printf("a = %u (binario: 0101)\n", a);
  printf("b = %u (binario: 0011)\n\n", b);

  // AND bit a bit: 1 solo si AMBOS bits son 1
  printf("a & b = %u  (0101 & 0011 = 0001)\n", a & b);  // 1

  // OR bit a bit: 1 si AL MENOS uno es 1
  printf("a | b = %u  (0101 | 0011 = 0111)\n", a | b);  // 7

  // XOR bit a bit: 1 si los bits son DIFERENTES
  printf("a ^ b = %u  (0101 ^ 0011 = 0110)\n", a ^ b);  // 6

  // NOT bit a bit: invierte todos los bits
  // (~5 en uint8_t: ~00000101 = 11111010 = 250)
  printf("~a    = %u  (invierte todos los bits)\n", (unsigned char)~a); // 250

  // Ejemplo práctico: sistema de permisos con flags
  printf("\n=== Flags de permisos (patron de WebGPU) ===\n");

  unsigned char LEER     = 1;  // 0001
  unsigned char ESCRIBIR = 2;  // 0010
  unsigned char EJECUTAR = 4;  // 0100

  // Combinar permisos con OR
  unsigned char permisos = LEER | EJECUTAR;  // 0101 = 5
  printf("Permisos (LEER | EJECUTAR) = %u\n", permisos);

  // Verificar un permiso con AND
  if (permisos & LEER) {
    printf("  -> Tiene permiso de LECTURA\n");
  }
  if (permisos & ESCRIBIR) {
    printf("  -> Tiene permiso de ESCRITURA\n");
  } else {
    printf("  -> NO tiene permiso de ESCRITURA\n");
  }
  if (permisos & EJECUTAR) {
    printf("  -> Tiene permiso de EJECUCION\n");
  }

  return 0;
}
