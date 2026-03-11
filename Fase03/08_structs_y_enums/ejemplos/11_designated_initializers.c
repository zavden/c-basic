#include <stdio.h>

// Designated initializers (C99): la feature que hace legible
// el código de WebGPU, Vulkan, y otras APIs de C.

typedef struct {
  const char *label;
  int size;
  int usage;
  int mapped;
} BufferDescriptor;

typedef struct {
  const char *code;
  const char *entry_point;
} ShaderDescriptor;

typedef struct {
  ShaderDescriptor vertex;
  ShaderDescriptor fragment;
  int topology;
  int samples;
} PipelineDescriptor;

void crear_buffer(const BufferDescriptor *desc) {
  printf("  Buffer: label=\"%s\", size=%d, usage=%d, mapped=%d\n",
         desc->label ? desc->label : "(null)",
         desc->size, desc->usage, desc->mapped);
}

void crear_pipeline(const PipelineDescriptor *desc) {
  printf("  Pipeline:\n");
  printf("    Vertex:   code=%s, entry=%s\n",
         desc->vertex.code, desc->vertex.entry_point);
  printf("    Fragment: code=%s, entry=%s\n",
         desc->fragment.code, desc->fragment.entry_point);
  printf("    Topology=%d, Samples=%d\n", desc->topology, desc->samples);
}

int main() {
  printf("=== Designated Initializers (C99) ===\n\n");

  // 1. Básico: nombrar cada campo
  printf("--- 1. Basico ---\n");
  BufferDescriptor buf1 = {
    .label = "VertexBuffer",
    .size = 1024,
    .usage = 0x20,  // Vertex
    .mapped = 0,
  };
  crear_buffer(&buf1);

  // 2. Campos omitidos = cero
  printf("\n--- 2. Campos omitidos ---\n");
  BufferDescriptor buf2 = {
    .size = 512,
    .usage = 0x40,
  };
  // label = NULL, mapped = 0
  crear_buffer(&buf2);

  // 3. Orden libre
  printf("\n--- 3. Orden libre ---\n");
  BufferDescriptor buf3 = {
    .mapped = 1,
    .label = "StagingBuffer",
    .usage = 0x08,
    .size = 256,
  };
  crear_buffer(&buf3);

  // 4. Structs anidados
  printf("\n--- 4. Anidados (patron WebGPU) ---\n");
  PipelineDescriptor pipeline = {
    .vertex = {
      .code = "shader.wgsl",
      .entry_point = "vs_main",
    },
    .fragment = {
      .code = "shader.wgsl",
      .entry_point = "fs_main",
    },
    .topology = 3,  // TriangleList
    .samples = 1,
  };
  crear_pipeline(&pipeline);

  // 5. Compound literal con designated init (temporal sin nombre)
  printf("\n--- 5. Compound literal ---\n");
  crear_buffer(&(BufferDescriptor){
    .label = "Temporal",
    .size = 64,
    .usage = 0x01,
  });

  // 6. Arrays con designated initializers
  printf("\n--- 6. Arrays ---\n");
  int sparse[10] = {
    [0] = 100,
    [3] = 300,
    [7] = 700,
    [9] = 900,
  };
  printf("  Array sparse: ");
  for (int i = 0; i < 10; i++) {
    printf("%d ", sparse[i]);
  }
  printf("\n");

  // 7. Patrón "zero-init then fill"
  printf("\n--- 7. Zero-init + fill ---\n");
  BufferDescriptor desc = {0};  // Todo a cero
  desc.size = 2048;
  desc.usage = 0x20 | 0x08;
  desc.label = "LateInit";
  crear_buffer(&desc);

  printf("\n=== Por que esto importa ===\n");
  printf("Sin designated init:\n");
  printf("  PipelineDesc p = {\"shader\", \"vs\", \"shader\", \"fs\", 3, 1};\n");
  printf("  (imposible saber que es cada valor)\n\n");
  printf("Con designated init:\n");
  printf("  PipelineDesc p = {\n");
  printf("    .vertex = {.code=\"shader\", .entry_point=\"vs\"},\n");
  printf("    .topology = 3,\n");
  printf("  };\n");
  printf("  (claro, legible, mantenible)\n");

  return 0;
}
