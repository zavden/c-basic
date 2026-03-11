#include <stdio.h>
#include <string.h>

int main() {
  // Un "buffer" es simplemente un array usado como contenedor temporal
  // de datos en bruto. Este concepto es la base de WebGPU y WebAssembly.

  // Buffer de bytes (como los que envías a la GPU)
  printf("=== Buffer de bytes ===\n");
  unsigned char buffer[16] = {0};  // 16 bytes inicializados a cero

  // Llenar con un patrón
  for (int i = 0; i < 16; i++) {
    buffer[i] = i * 10;
  }

  // Imprimir como hexadecimal (así se ven los datos en depuradores de GPU)
  printf("Contenido hex: ");
  for (int i = 0; i < 16; i++) {
    printf("%02X ", buffer[i]);
  }
  printf("\n");

  // Buffer de floats (como un vertex buffer)
  printf("\n=== Buffer de floats (simulando vertices) ===\n");
  // Triángulo: 3 vértices, cada uno con x, y, z
  float vertices[] = {
      // x      y      z
      0.0f,  0.5f,  0.0f,   // vértice 0 (arriba)
      -0.5f, -0.5f, 0.0f,   // vértice 1 (abajo izq)
      0.5f,  -0.5f, 0.0f    // vértice 2 (abajo der)
  };

  int num_vertices = 3;
  int componentes_por_vertice = 3;  // x, y, z

  for (int v = 0; v < num_vertices; v++) {
    int offset = v * componentes_por_vertice;
    printf("  Vertice %d: (%.1f, %.1f, %.1f)\n", v, vertices[offset],
           vertices[offset + 1], vertices[offset + 2]);
  }

  printf("\nTamano del buffer: %zu bytes\n", sizeof(vertices));
  printf("Bytes por vertice (stride): %zu\n",
         componentes_por_vertice * sizeof(float));

  // memset: llenar un buffer con un valor
  printf("\n=== memset: limpiar buffer ===\n");
  int datos[5] = {1, 2, 3, 4, 5};
  printf("Antes: ");
  for (int i = 0; i < 5; i++) printf("%d ", datos[i]);
  printf("\n");

  memset(datos, 0, sizeof(datos));  // Llenar todo con ceros (byte a byte)
  printf("Despues de memset(0): ");
  for (int i = 0; i < 5; i++) printf("%d ", datos[i]);
  printf("\n");

  // memcpy: copiar un buffer a otro
  printf("\n=== memcpy: copiar buffer ===\n");
  int origen[] = {10, 20, 30};
  int destino[3];
  memcpy(destino, origen, sizeof(origen));  // Copia bytes crudos
  printf("Destino: ");
  for (int i = 0; i < 3; i++) printf("%d ", destino[i]);
  printf("\n");

  return 0;
}
