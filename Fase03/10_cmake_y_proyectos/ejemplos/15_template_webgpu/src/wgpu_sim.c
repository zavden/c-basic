#include <stdio.h>
#include "wgpu_sim.h"

static int next_id = 1;

int wgpu_device_init(WGPUDevice *device, int ancho, int alto) {
  device->ancho = ancho;
  device->alto = alto;
  device->inicializado = 1;
  printf("[WGPU] Device creado: %dx%d\n", ancho, alto);
  return 0;
}

void wgpu_device_destroy(WGPUDevice *device) {
  printf("[WGPU] Device destruido\n");
  device->inicializado = 0;
}

WGPUBuffer wgpu_create_buffer(WGPUDevice *device,
                               const WGPUBufferDescriptor *desc) {
  (void)device;
  WGPUBuffer buf = {.id = next_id++, .size = desc->size};
  printf("[WGPU] Buffer creado: id=%d, label=\"%s\", size=%d, usage=0x%X\n",
         buf.id, desc->label ? desc->label : "(null)",
         desc->size, desc->usage);
  return buf;
}

WGPUShaderModule wgpu_create_shader(WGPUDevice *device,
                                     const WGPUShaderDescriptor *desc) {
  (void)device;
  WGPUShaderModule mod = {.id = next_id++};
  printf("[WGPU] ShaderModule creado: id=%d, entry=\"%s\"\n",
         mod.id, desc->entry_point);
  return mod;
}
