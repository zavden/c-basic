// RETO 04: Manipulador de Bits - Sistema de Permisos
// Enunciado: Simula un sistema de permisos de archivo al estilo Unix usando
// operadores bit a bit. Define 3 flags de permiso con shifts:
//
//   PERMISO_LEER     = (1 << 0)   // bit 0 = 1
//   PERMISO_ESCRIBIR = (1 << 1)   // bit 1 = 2
//   PERMISO_EJECUTAR = (1 << 2)   // bit 2 = 4
//
// REQUISITOS:
// 1. Define las 3 constantes de permiso con #define y shifts (<<).
// 2. Crea una variable 'permisos' tipo unsigned char inicializada a 0.
// 3. Activa los permisos de LEER y ESCRIBIR usando OR bit a bit (|).
// 4. Imprime el valor numérico de 'permisos'.
// 5. Verifica e imprime si cada permiso está activo usando AND bit a bit (&).
// 6. Desactiva el permiso de ESCRIBIR usando AND con NOT (~).
//    Pista: permisos = permisos & ~PERMISO_ESCRIBIR;
// 7. Vuelve a imprimir el estado de cada permiso para confirmar el cambio.
// - Debe compilar sin warnings con: gcc -Wall -Wextra -std=c11
//
// Escribe tu código a partir de aquí abajo:

#include <stdio.h>

int main() {
  // TODO: Implementa tu sistema de permisos aquí
  return 0;
}
