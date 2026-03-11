#include <stdio.h>

// Practicar watchpoints: GDB se detiene cuando una variable cambia.
// Sesión sugerida:
//   (gdb) break main
//   (gdb) run
//   (gdb) next           ← hasta que 'saldo' exista
//   (gdb) watch saldo    ← watchpoint en saldo
//   (gdb) continue
//   → GDB se detiene cada vez que saldo cambia
//   → Muestra: Old value = X, New value = Y

void depositar(float *saldo, float monto) {
  if (monto > 0) {
    *saldo += monto;
    printf("  Deposito: +%.2f → Saldo: %.2f\n", monto, *saldo);
  }
}

void retirar(float *saldo, float monto) {
  if (monto > 0 && monto <= *saldo) {
    *saldo -= monto;
    printf("  Retiro:   -%.2f → Saldo: %.2f\n", monto, *saldo);
  } else {
    printf("  Retiro:   RECHAZADO (saldo insuficiente)\n");
  }
}

int main() {
  printf("=== Watchpoints ===\n\n");

  float saldo = 1000.0f;
  printf("Saldo inicial: %.2f\n\n", saldo);

  // Cada operación modifica saldo → el watchpoint se activa
  depositar(&saldo, 500.0f);
  depositar(&saldo, 250.0f);
  retirar(&saldo, 300.0f);
  retirar(&saldo, 2000.0f);  // Rechazado
  depositar(&saldo, 100.0f);
  retirar(&saldo, 1550.0f);  // Deja saldo en 0

  printf("\nSaldo final: %.2f\n", saldo);

  // Watchpoint en un array
  printf("\n--- Array con watchpoint ---\n");
  int datos[5] = {0, 0, 0, 0, 0};
  // (gdb) watch datos[2] → se detiene cuando datos[2] cambia

  for (int i = 0; i < 5; i++) {
    datos[i] = (i + 1) * 10;
    printf("  datos[%d] = %d\n", i, datos[i]);
  }

  return 0;
}
