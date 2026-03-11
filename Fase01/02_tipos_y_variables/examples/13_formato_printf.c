#include <stdio.h>

int main() {
  // printf tiene controles de formato poderosos para alinear y
  // redondear números. Muy útil para tablas y datos legibles.

  double pi = 3.141592653589793;
  int cantidad = 7;

  printf("=== Control de decimales ===\n");
  printf("pi con 2 decimales:  %.2f\n", pi);     // 3.14
  printf("pi con 5 decimales:  %.5f\n", pi);     // 3.14159
  printf("pi con 0 decimales:  %.0f\n", pi);     // 3
  printf("pi por defecto:      %f\n", pi);       // 3.141593 (6 decimales)

  printf("\n=== Ancho minimo y alineacion ===\n");
  // %10d = ancho mínimo 10, alineado a la derecha
  printf("[%10d]\n", cantidad);     // [         7]
  // %-10d = alineado a la izquierda
  printf("[%-10d]\n", cantidad);    // [7         ]
  // %010d = relleno con ceros
  printf("[%010d]\n", cantidad);    // [0000000007]

  printf("\n=== Tabla formateada ===\n");
  printf("%-15s %8s %10s\n", "Producto", "Cant.", "Precio");
  printf("%-15s %8d %10.2f\n", "Teclado", 2, 29.99);
  printf("%-15s %8d %10.2f\n", "Monitor", 1, 199.50);
  printf("%-15s %8d %10.2f\n", "Cable USB", 5, 3.75);

  // Notación científica con %e
  printf("\n=== Notacion cientifica ===\n");
  double distancia = 149600000000.0; // Tierra-Sol en metros
  printf("Distancia: %e metros\n", distancia);
  printf("Distancia: %.2e metros\n", distancia);

  // Hexadecimal con %x
  printf("\n=== Hexadecimal ===\n");
  printf("255 en hex: %x\n", 255);    // ff
  printf("255 en HEX: %X\n", 255);    // FF
  printf("255 en hex con 0x: 0x%02x\n", 255);  // 0xff

  return 0;
}
