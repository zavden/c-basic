# Designated Initializers: Inicialización Nombrada

## El problema de la inicialización posicional

```c
typedef struct {
    float x, y, z;
    float r, g, b, a;
    int visible;
} Vertice;

// Inicialización posicional: ¿cuál es cuál?
Vertice v = {1.0, 2.0, 3.0, 0.5, 0.8, 0.2, 1.0, 1};
// ¿El 0.5 es z o r? ¿El último 1 es alpha o visible?
```

## La solución: designated initializers (C99)

```c
Vertice v = {
    .x = 1.0, .y = 2.0, .z = 3.0,
    .r = 0.5, .g = 0.8, .b = 0.2, .a = 1.0,
    .visible = 1,
};
```

Ventajas:
- **Legible**: sabes exactamente qué campo es cada valor.
- **Orden libre**: no necesitas seguir el orden de declaración.
- **Campos omitidos = cero**: los campos que no mencionas se inicializan a 0.
- **Mantenible**: si añades campos al struct, el código existente sigue compilando.

## Campos omitidos

```c
Vertice v = {
    .x = 1.0,
    .visible = 1,
};
// y=0, z=0, r=0, g=0, b=0, a=0 (todos cero por defecto)
```

Esto es extremadamente útil para APIs con muchos campos opcionales (como WebGPU).

## Con structs anidados

```c
typedef struct {
    struct { float x, y; } posicion;
    struct { float r, g, b; } color;
} Punto2D;

Punto2D p = {
    .posicion = {.x = 10, .y = 20},
    .color = {.r = 1.0, .g = 0.0, .b = 0.0},
};
```

## Con arrays

```c
int arr[5] = {
    [0] = 10,
    [2] = 30,
    [4] = 50,
};
// arr = {10, 0, 30, 0, 50}
```

## Patrón WebGPU: "zero-init then fill"

WebGPU frecuentemente inicializa un descriptor a cero y luego rellena solo los campos necesarios:

```c
WGPUBufferDescriptor desc = {0};  // Todo a cero
desc.size = 1024;
desc.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
```

O equivalente con designated initializers:

```c
WGPUBufferDescriptor desc = {
    .size = 1024,
    .usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst,
};
// .label = NULL, .mappedAtCreation = false (implícitos por ser 0)
```

## Comparación con Python

```python
# Python: keyword arguments
punto = Punto(x=10, y=20)

# Python: dict
config = {"size": 1024, "usage": "vertex"}
```

```c
// C: designated initializers
Punto punto = {.x = 10, .y = 20};
```

La sintaxis `.campo = valor` de C99 es lo más parecido que tiene C a los keyword arguments de Python.

## Nota: C vs C++

Los designated initializers son una característica de **C99**. En C++, no fueron soportados hasta **C++20**, y con restricciones (deben estar en orden). Esto es una de las razones por las que muchos proyectos de gráficos (WebGPU, Vulkan) prefieren C puro para sus APIs.
