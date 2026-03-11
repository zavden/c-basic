# Punteros a Structs y el Operador `->`

## El problema: pasar structs por valor

Cuando pasas un struct a una función, C hace una **copia completa**:

```c
typedef struct {
    char nombre[100];
    int datos[1000];
} DatosGrandes;  // ~4100 bytes

void procesar(DatosGrandes d) {
    // d es una COPIA de 4100 bytes (lento, desperdicio de memoria)
    // Modificar d NO afecta al original
}
```

Problemas:
- **Ineficiente**: copiar miles de bytes cada vez.
- **No modifica el original**: la función trabaja con una copia.

## La solución: pasar por puntero

```c
void procesar(DatosGrandes *d) {
    // d es un puntero (8 bytes), no una copia
    // Modificar *d SÍ afecta al original
}
```

## El operador `->`

Para acceder a campos a través de un puntero, tienes dos opciones:

```c
typedef struct {
    float x, y;
} Punto;

Punto p = {10.0, 20.0};
Punto *ptr = &p;

// Opción 1: desreferenciar y luego acceder (feo)
(*ptr).x = 30.0;

// Opción 2: operador -> (limpio, idiomático)
ptr->x = 30.0;

// Son EXACTAMENTE equivalentes:
// ptr->campo  ≡  (*ptr).campo
```

`->` es la forma estándar. **Nunca** verás `(*ptr).campo` en código real.

## Patrones de uso

### Función que lee un struct (const)

```c
void imprimir_punto(const Punto *p) {
    printf("(%f, %f)\n", p->x, p->y);
    // p->x = 0;  // ERROR: p es const
}
```

### Función que modifica un struct

```c
void mover(Punto *p, float dx, float dy) {
    p->x += dx;
    p->y += dy;
}
```

### Constructor (patrón común en C)

```c
Punto crear_punto(float x, float y) {
    Punto p = {.x = x, .y = y};
    return p;  // Retorna una copia (OK para structs pequeños)
}

// Para structs grandes: crear en el heap
Punto *crear_punto_heap(float x, float y) {
    Punto *p = malloc(sizeof(Punto));
    if (p == NULL) return NULL;
    p->x = x;
    p->y = y;
    return p;  // El llamante debe hacer free
}
```

## Regla de oro

| Tamaño del struct | Pasar como | Razón |
|-------------------|-----------|-------|
| Pequeño (≤ 16 bytes) | Valor o puntero | Copia es barata |
| Grande (> 16 bytes) | **Siempre puntero** | Copia es cara |
| Debe modificarse | **Siempre puntero** | Valor es una copia |
| Solo lectura | `const Punto *` | Documenta intención |

## Conexión con WebGPU

Toda la API de WebGPU pasa structs por puntero:

```c
// wgpuDeviceCreateBuffer recibe un PUNTERO al descriptor
WGPUBuffer wgpuDeviceCreateBuffer(
    WGPUDevice device,
    const WGPUBufferDescriptor *descriptor  // <- puntero con const
);
```

El `const` indica que la función solo **lee** el descriptor, no lo modifica. Es el patrón más frecuente en APIs de C.
