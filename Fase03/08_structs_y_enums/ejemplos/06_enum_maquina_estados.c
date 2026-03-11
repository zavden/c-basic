#include <stdio.h>

// Una máquina de estados es uno de los usos más comunes de enums en C.
// Cada estado define qué puede hacer el sistema y a qué estado puede pasar.

typedef enum {
  ESTADO_MENU,
  ESTADO_JUGANDO,
  ESTADO_PAUSA,
  ESTADO_GAME_OVER,
  ESTADO_COUNT  // Truco: el último valor == número de estados
} EstadoJuego;

const char *estado_nombre(EstadoJuego e) {
  const char *nombres[] = {
    [ESTADO_MENU]      = "Menu Principal",
    [ESTADO_JUGANDO]   = "Jugando",
    [ESTADO_PAUSA]     = "Pausa",
    [ESTADO_GAME_OVER] = "Game Over",
  };
  if (e >= 0 && e < ESTADO_COUNT) return nombres[e];
  return "Desconocido";
}

// Simular transiciones
EstadoJuego transicion(EstadoJuego actual, char input) {
  switch (actual) {
    case ESTADO_MENU:
      if (input == 'j') return ESTADO_JUGANDO;
      break;
    case ESTADO_JUGANDO:
      if (input == 'p') return ESTADO_PAUSA;
      if (input == 'm') return ESTADO_GAME_OVER;
      break;
    case ESTADO_PAUSA:
      if (input == 'r') return ESTADO_JUGANDO;
      if (input == 'q') return ESTADO_MENU;
      break;
    case ESTADO_GAME_OVER:
      if (input == 'r') return ESTADO_MENU;
      break;
    default:
      break;
  }
  return actual;  // Sin cambio
}

int main() {
  printf("=== Maquina de estados con enum ===\n\n");

  // Secuencia de inputs simulados
  char inputs[] = {'j', 'p', 'r', 'm', 'r', 'j'};
  int n = sizeof(inputs) / sizeof(inputs[0]);

  EstadoJuego estado = ESTADO_MENU;
  printf("Estado inicial: [%s]\n\n", estado_nombre(estado));

  for (int i = 0; i < n; i++) {
    EstadoJuego nuevo = transicion(estado, inputs[i]);
    printf("  Input '%c': [%s] -> [%s]",
           inputs[i], estado_nombre(estado), estado_nombre(nuevo));
    if (nuevo == estado) {
      printf(" (sin cambio)");
    }
    printf("\n");
    estado = nuevo;
  }

  printf("\nEstado final: [%s]\n", estado_nombre(estado));

  // Flags con potencias de 2 (bitfield pattern)
  printf("\n=== Enum como flags (bitwise) ===\n");
  typedef enum {
    PERM_NONE    = 0,       // 0b000
    PERM_READ    = 1 << 0,  // 0b001 = 1
    PERM_WRITE   = 1 << 1,  // 0b010 = 2
    PERM_EXECUTE = 1 << 2,  // 0b100 = 4
  } Permiso;

  int permisos = PERM_READ | PERM_WRITE;  // Combinar con OR
  printf("Permisos: %d (READ | WRITE)\n", permisos);
  printf("  Puede leer?     %s\n", (permisos & PERM_READ) ? "SI" : "NO");
  printf("  Puede escribir?  %s\n", (permisos & PERM_WRITE) ? "SI" : "NO");
  printf("  Puede ejecutar?  %s\n", (permisos & PERM_EXECUTE) ? "SI" : "NO");

  // Añadir permiso
  permisos |= PERM_EXECUTE;
  printf("\nDespues de anadir EXECUTE: %d\n", permisos);
  printf("  Puede ejecutar?  %s\n", (permisos & PERM_EXECUTE) ? "SI" : "NO");

  // Quitar permiso
  permisos &= ~PERM_WRITE;
  printf("\nDespues de quitar WRITE: %d\n", permisos);
  printf("  Puede escribir?  %s\n", (permisos & PERM_WRITE) ? "SI" : "NO");

  return 0;
}
