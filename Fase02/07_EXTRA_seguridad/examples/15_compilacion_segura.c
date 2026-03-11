#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Este programa existe para ser compilado con DISTINTOS niveles
// de flags de seguridad y ver las diferencias.
//
// Prueba compilar con cada línea y observa los warnings:
//
// NIVEL 0 (sin protección):
//   gcc programa.c -o programa
//
// NIVEL 1 (básico, MÍNIMO aceptable):
//   gcc -Wall -Wextra -std=c11 programa.c -o programa
//
// NIVEL 2 (recomendado para proyectos):
//   gcc -Wall -Wextra -Wpedantic -std=c11 \
//       -Wformat=2 -Wformat-security \
//       -Wconversion -Wsign-conversion -Wshadow \
//       -fstack-protector-strong -D_FORTIFY_SOURCE=2 \
//       programa.c -o programa
//
// NIVEL 3 (desarrollo/testing):
//   gcc -Wall -Wextra -Wpedantic -Werror -std=c11 \
//       -fsanitize=address,undefined \
//       -fno-omit-frame-pointer -g \
//       programa.c -o programa

int main() {
  printf("============================================\n");
  printf("  GUIA DE COMPILACION SEGURA EN C\n");
  printf("============================================\n\n");

  printf("=== NIVEL 0: Sin flags (PELIGROSO) ===\n");
  printf("  gcc programa.c\n");
  printf("  - Sin warnings.\n");
  printf("  - Sin protecciones de stack.\n");
  printf("  - No usar NUNCA en codigo serio.\n\n");

  printf("=== NIVEL 1: Basico (MINIMO) ===\n");
  printf("  gcc -Wall -Wextra -std=c11 programa.c\n");
  printf("  -Wall          Mayoria de warnings comunes.\n");
  printf("  -Wextra        Warnings adicionales.\n");
  printf("  -std=c11       Estandar moderno (elimina gets).\n\n");

  printf("=== NIVEL 2: Proyecto (RECOMENDADO) ===\n");
  printf("  gcc -Wall -Wextra -Wpedantic -std=c11 \\\n");
  printf("      -Wformat=2 -Wformat-security \\\n");
  printf("      -Wconversion -Wsign-conversion -Wshadow \\\n");
  printf("      -fstack-protector-strong \\\n");
  printf("      -D_FORTIFY_SOURCE=2 programa.c\n\n");
  printf("  -Wpedantic            No extensiones no estandar.\n");
  printf("  -Wformat=2            Verificacion estricta de printf.\n");
  printf("  -Wformat-security     Avisa si formato no es literal.\n");
  printf("  -Wconversion          Conversiones que pierden datos.\n");
  printf("  -Wsign-conversion     Mezcla signed/unsigned.\n");
  printf("  -Wshadow              Variable local oculta otra.\n");
  printf("  -fstack-protector-strong  Canarios en el stack.\n");
  printf("  -D_FORTIFY_SOURCE=2   Checks de runtime en libc.\n\n");

  printf("=== NIVEL 3: Testing (MAXIMO) ===\n");
  printf("  gcc -Wall -Wextra -Wpedantic -Werror -std=c11 \\\n");
  printf("      -fsanitize=address,undefined \\\n");
  printf("      -fno-omit-frame-pointer -g programa.c\n\n");
  printf("  -Werror            Warnings son errores.\n");
  printf("  -fsanitize=address ASan: overflow, use-after-free.\n");
  printf("  -fsanitize=undefined UBSan: signed overflow, etc.\n");
  printf("  -g                 Info de debug para stack traces.\n\n");

  printf("=== HERRAMIENTAS EXTERNAS ===\n\n");
  printf("  Valgrind (leaks y accesos invalidos):\n");
  printf("    valgrind --leak-check=full ./programa\n\n");
  printf("  cppcheck (analisis estatico):\n");
  printf("    cppcheck --enable=all programa.c\n\n");
  printf("  GCC analyzer (analisis estatico, GCC 10+):\n");
  printf("    gcc -fanalyzer programa.c\n\n");

  printf("=== MAKEFILE DEFENSIVO ===\n\n");
  printf("  CC=gcc\n");
  printf("  CFLAGS=-Wall -Wextra -Wpedantic -std=c11 \\\n");
  printf("         -Wformat=2 -Wformat-security \\\n");
  printf("         -Wconversion -Wsign-conversion \\\n");
  printf("         -fstack-protector-strong \\\n");
  printf("         -D_FORTIFY_SOURCE=2\n");
  printf("  DEBUG=-g -fsanitize=address,undefined\n\n");
  printf("  %%: %%.c\n");
  printf("  \t$(CC) $(CFLAGS) $< -o $@\n\n");
  printf("  debug: CFLAGS += $(DEBUG)\n");
  printf("  debug: all\n\n");

  printf("============================================\n");
  printf("  RESUMEN: Compila SIEMPRE con al menos\n");
  printf("  -Wall -Wextra -std=c11 como MINIMO.\n");
  printf("  Usa sanitizers durante el desarrollo.\n");
  printf("  Usa Valgrind antes de entregar.\n");
  printf("============================================\n");

  return 0;
}
