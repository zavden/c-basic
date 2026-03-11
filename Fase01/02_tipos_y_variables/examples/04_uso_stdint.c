#include <stdint.h>
#include <stdio.h>

int main() {
  // <stdint.h> nos da tipos con tamaño GARANTIZADO.
  // El nombre lo dice todo: int32_t = entero de 32 bits, siempre.
  // Esto es CRÍTICO para WebAssembly y WebGPU.

  uint8_t  byte_color = 255;    // 1 byte, 0-255 (perfecto para colores RGBA)
  int16_t  altitud = -430;      // 2 bytes, con signo (Mar Muerto: -430m)
  int32_t  poblacion = 8000000; // 4 bytes, con signo
  uint64_t estrellas = 100000000000ULL; // 8 bytes, sin signo (100 mil millones)

  printf("=== Tipos de <stdint.h> ===\n\n");
  printf("uint8_t  byte_color = %u   (tamaño: %zu byte)\n",
         byte_color, sizeof(byte_color));
  printf("int16_t  altitud    = %d  (tamaño: %zu bytes)\n",
         altitud, sizeof(altitud));
  printf("int32_t  poblacion  = %d (tamaño: %zu bytes)\n",
         poblacion, sizeof(poblacion));
  printf("uint64_t estrellas  = %llu (tamaño: %zu bytes)\n",
         estrellas, sizeof(estrellas));

  // Ejemplo práctico: un píxel RGBA como lo vería la GPU
  uint8_t pixel[4] = {255, 128, 0, 255}; // Naranja, opacidad total
  printf("\nPixel RGBA: R=%u G=%u B=%u A=%u\n",
         pixel[0], pixel[1], pixel[2], pixel[3]);

  return 0;
}
