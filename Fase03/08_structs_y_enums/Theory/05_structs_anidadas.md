# Structs Anidadas: Structs dentro de Structs

## Concepto

Un struct puede contener otros structs como campos. Esto permite modelar datos jerárquicos complejos:

```c
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float r, g, b, a;
} Color;

typedef struct {
    Vec2 posicion;
    Vec2 velocidad;
    Color color;
    float radio;
} Particula;
```

## Acceso a campos anidados

Se encadenan los operadores `.` y `->`:

```c
Particula p;
p.posicion.x = 10.0;
p.color.r = 1.0;
p.color.a = 0.5;

Particula *ptr = &p;
ptr->posicion.x = 20.0;
ptr->color.g = 0.8;
```

## Inicialización anidada

Con designated initializers (C99), se ven muy limpias:

```c
Particula p = {
    .posicion = {10.0, 20.0},
    .velocidad = {1.0, -0.5},
    .color = {.r = 1.0, .g = 0.0, .b = 0.0, .a = 1.0},
    .radio = 5.0
};
```

## Memoria

Los structs anidados se almacenan **contiguamente**, no como punteros:

```c
// Particula en memoria:
// [posicion.x][posicion.y][velocidad.x][velocidad.y][r][g][b][a][radio]
// Todo contiguo, sin indirecciones
```

Esto es más eficiente que en Python, donde cada objeto anidado es una referencia a otro objeto en el heap.

## El patrón de WebGPU: descriptors anidados

WebGPU usa structs anidados extensivamente para configurar el pipeline gráfico:

```c
WGPUVertexBufferLayout vertexLayout = {
    .arrayStride = sizeof(float) * 5,
    .stepMode = WGPUVertexStepMode_Vertex,
    .attributeCount = 2,
    .attributes = (WGPUVertexAttribute[]){
        {.format = WGPUVertexFormat_Float32x2, .offset = 0, .shaderLocation = 0},
        {.format = WGPUVertexFormat_Float32x3, .offset = 8, .shaderLocation = 1},
    },
};

WGPURenderPipelineDescriptor pipelineDesc = {
    .vertex = {
        .module = shaderModule,
        .entryPoint = "vs_main",
        .bufferCount = 1,
        .buffers = &vertexLayout,
    },
    .primitive = {
        .topology = WGPUPrimitiveTopology_TriangleList,
    },
    .fragment = &(WGPUFragmentState){
        .module = shaderModule,
        .entryPoint = "fs_main",
        .targetCount = 1,
        .targets = &(WGPUColorTargetState){
            .format = swapChainFormat,
        },
    },
};
```

Si entiendes structs anidados con designated initializers, puedes leer y escribir este código de WebGPU directamente.

## Struct con puntero a otro struct

A veces un campo es un **puntero** a otro struct (en vez de contenerlo directamente):

```c
typedef struct {
    Vec2 posicion;
    Color *color;      // Puntero: el Color vive en otro sitio
} Sprite;
```

Diferencia:
- `Color color` → el Color está **dentro** del Sprite (contiguo)
- `Color *color` → el Color está **fuera** (el Sprite solo tiene un puntero de 8 bytes)

WebGPU usa ambos patrones: campos directos para configuración simple, punteros para datos compartidos o opcionales.
