#include <stdio.h>

// Enum básico: valores automáticos (0, 1, 2, ...)
typedef enum {
  ROJO,     // 0
  VERDE,    // 1
  AZUL,     // 2
} Color;

// Enum con valores explícitos
typedef enum {
  HTTP  = 80,
  HTTPS = 443,
  SSH   = 22,
  FTP   = 21,
} Puerto;

// Enum mixto: valores automáticos continúan desde el último explícito
typedef enum {
  BAJO   = 10,
  MEDIO,       // 11
  ALTO,        // 12
  CRITICO = 50,
  FATAL,       // 51
} NivelLog;

// Helper: nombre del color como string
const char *color_nombre(Color c) {
  switch (c) {
    case ROJO:  return "Rojo";
    case VERDE: return "Verde";
    case AZUL:  return "Azul";
    default:    return "Desconocido";
  }
}

int main() {
  printf("=== Enum basico ===\n\n");

  // Los valores son enteros
  printf("--- Valores de Color ---\n");
  printf("ROJO  = %d\n", ROJO);
  printf("VERDE = %d\n", VERDE);
  printf("AZUL  = %d\n", AZUL);
  printf("sizeof(Color) = %zu (es un int)\n\n", sizeof(Color));

  // Usar en variables
  Color favorito = AZUL;
  printf("Mi color favorito: %s (%d)\n\n", color_nombre(favorito), favorito);

  // Enum con valores explícitos
  printf("--- Puertos ---\n");
  printf("HTTP  = %d\n", HTTP);
  printf("HTTPS = %d\n", HTTPS);
  printf("SSH   = %d\n", SSH);
  printf("FTP   = %d\n\n", FTP);

  // Enum mixto
  printf("--- Niveles de log ---\n");
  printf("BAJO    = %d\n", BAJO);
  printf("MEDIO   = %d (auto: BAJO + 1)\n", MEDIO);
  printf("ALTO    = %d (auto: MEDIO + 1)\n", ALTO);
  printf("CRITICO = %d (explicito)\n", CRITICO);
  printf("FATAL   = %d (auto: CRITICO + 1)\n\n", FATAL);

  // switch con enum (el compilador avisa si falta un caso)
  printf("--- switch con enum ---\n");
  Color colores[] = {ROJO, VERDE, AZUL};
  for (int i = 0; i < 3; i++) {
    printf("  %s", color_nombre(colores[i]));
    switch (colores[i]) {
      case ROJO:  printf(" -> Parar\n"); break;
      case VERDE: printf(" -> Avanzar\n"); break;
      case AZUL:  printf(" -> Cielo\n"); break;
    }
  }

  // Un enum ES un int: se puede usar en aritmética (pero no deberías)
  printf("\n--- Enum como int (valido pero no recomendado) ---\n");
  Color c = ROJO;
  c = c + 1;  // Ahora c == VERDE (1)
  printf("ROJO + 1 = %s (%d)\n", color_nombre(c), c);
  c = 99;     // Valido en C (no hay type safety)
  printf("c = 99 → %s (%d)\n", color_nombre(c), c);

  return 0;
}
