#ifndef WGPU_SIM_H
#define WGPU_SIM_H

// Simulación simplificada de tipos WebGPU.
// En Fase04 se reemplazará por la API real de wgpu-native.

typedef struct {
  const char *label;
  int size;
  int usage;
} WGPUBufferDescriptor;

typedef struct {
  int id;
  int size;
} WGPUBuffer;

typedef struct {
  const char *code;
  const char *entry_point;
} WGPUShaderDescriptor;

typedef struct {
  int id;
} WGPUShaderModule;

typedef struct {
  int ancho, alto;
  int inicializado;
} WGPUDevice;

// API simulada
int wgpu_device_init(WGPUDevice *device, int ancho, int alto);
void wgpu_device_destroy(WGPUDevice *device);

WGPUBuffer wgpu_create_buffer(WGPUDevice *device,
                               const WGPUBufferDescriptor *desc);
WGPUShaderModule wgpu_create_shader(WGPUDevice *device,
                                     const WGPUShaderDescriptor *desc);

#endif
