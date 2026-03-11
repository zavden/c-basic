#include <stdio.h>
#include <stdlib.h>
#include "wgpu_sim.h"
#include "shader_loader.h"

// Template de proyecto WebGPU.
// Usa TODAS las técnicas aprendidas:
// - Structs y enums (Módulo 08)
// - File I/O para cargar shaders (Módulo 09)
// - Compilación separada y CMake (Módulo 10)
// - Designated initializers para descriptors

int main() {
  printf("=== %s v%s ===\n", APP_NAME, APP_VERSION);
  printf("Template de proyecto WebGPU\n\n");

  // 1. Crear device
  WGPUDevice device;
  if (wgpu_device_init(&device, 800, 600) != 0) {
    fprintf(stderr, "Error al crear device\n");
    return 1;
  }

  // 2. Cargar shader desde archivo
  long shader_tam;
  char *shader_code = cargar_shader("shaders/triangle.wgsl", &shader_tam);
  if (shader_code == NULL) {
    wgpu_device_destroy(&device);
    return 1;
  }

  // 3. Crear shader module (patrón descriptor con designated init)
  WGPUShaderModule shader = wgpu_create_shader(&device, &(WGPUShaderDescriptor){
    .code = shader_code,
    .entry_point = "vs_main",
  });

  // 4. Crear buffer de vértices (patrón descriptor)
  WGPUBuffer vertex_buf = wgpu_create_buffer(&device, &(WGPUBufferDescriptor){
    .label = "VertexBuffer",
    .size = 3 * 5 * 4,  // 3 vértices, 5 floats cada uno, 4 bytes por float
    .usage = 0x20,       // Vertex
  });

  // 5. Crear uniform buffer
  WGPUBuffer uniform_buf = wgpu_create_buffer(&device, &(WGPUBufferDescriptor){
    .label = "UniformBuffer",
    .size = 64,          // mat4x4
    .usage = 0x40,       // Uniform
  });

  // Resumen
  printf("\n=== Recursos creados ===\n");
  printf("  Device: %dx%d\n", device.ancho, device.alto);
  printf("  Shader: id=%d (%ld bytes)\n", shader.id, shader_tam);
  printf("  Vertex buffer: id=%d (%d bytes)\n", vertex_buf.id, vertex_buf.size);
  printf("  Uniform buffer: id=%d (%d bytes)\n", uniform_buf.id, uniform_buf.size);

  // Cleanup
  printf("\n=== Cleanup ===\n");
  free(shader_code);
  wgpu_device_destroy(&device);

  printf("\nEste template se conectara con wgpu-native real en Fase04.\n");

  return 0;
}
