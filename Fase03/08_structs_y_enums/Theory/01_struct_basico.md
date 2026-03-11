# Structs: Agrupar Datos Relacionados

## ¿Qué es un struct?

Un `struct` agrupa variables de distintos tipos bajo un solo nombre. Es como un `dict` de Python con claves fijas, o una `@dataclass` sin métodos.

```python
# Python
class Punto:
    def __init__(self, x, y):
        self.x = x
        self.y = y
```

```c
// C
struct Punto {
    float x;
    float y;
};
```

La diferencia clave: en C, el struct tiene un **tamaño fijo en memoria** determinado en compilación. No puedes añadir campos nuevos en ejecución.

## Declaración

```c
struct Punto {
    float x;
    float y;
};
// Cada campo ocupa un espacio contiguo en memoria
// sizeof(struct Punto) = 8 (dos floats de 4 bytes)
```

## Crear variables

```c
struct Punto p1;           // Sin inicializar (campos con basura)
struct Punto p2 = {1.0, 2.0};  // Inicialización por posición
struct Punto p3 = {.x = 3.0, .y = 4.0};  // Designated initializers (C99)
struct Punto p4 = {0};     // Todos los campos a cero
```

## Acceder a campos: operador `.`

```c
struct Punto p = {10.0, 20.0};
printf("x = %f\n", p.x);   // Leer
p.y = 30.0;                 // Escribir
```

## Memoria

Un struct es un bloque contiguo. Los campos se almacenan en el orden de declaración:

```
struct Punto p = {1.0, 2.0};

Dirección:  [p]          [p+4]
            ┌────────────┬────────────┐
            │  x = 1.0   │  y = 2.0   │
            │  (4 bytes)  │  (4 bytes)  │
            └────────────┴────────────┘
            sizeof(struct Punto) = 8
```

## Padding y alineación

El compilador puede insertar bytes de **padding** entre campos para alinearlos a direcciones eficientes:

```c
struct Ejemplo {
    char  a;    // 1 byte
    // 3 bytes de padding (para alinear b a 4 bytes)
    int   b;    // 4 bytes
    char  c;    // 1 byte
    // 3 bytes de padding final
};
// sizeof = 12, no 6 como esperarías
```

Puedes verificarlo con `sizeof` y con `offsetof` de `<stddef.h>`.

## Comparación con Python

| Aspecto | Python (`@dataclass`) | C (`struct`) |
|---------|----------------------|-------------|
| Campos | Dinámicos (puedes añadir) | Fijos (compilación) |
| Tamaño | Variable, gestionado por GC | Fijo, conocido en compilación |
| Métodos | Sí | No (solo datos) |
| Herencia | Sí | No |
| Acceso | `obj.campo` | `var.campo` |
| Memoria | Heap (automático) | Stack o heap (tú decides) |

## ¿Por qué importa para WebGPU?

Toda la API de WebGPU en C está basada en structs. Los **descriptors** que configuran pipelines, buffers, texturas, etc., son structs con campos que el programador rellena:

```c
WGPUBufferDescriptor desc = {
    .size = 1024,
    .usage = WGPUBufferUsage_Vertex,
    .mappedAtCreation = false,
};
WGPUBuffer buffer = wgpuDeviceCreateBuffer(device, &desc);
```
