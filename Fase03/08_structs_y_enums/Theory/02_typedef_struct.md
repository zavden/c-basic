# `typedef struct`: Alias para Structs

## El problema: `struct` en cada uso

Sin `typedef`, necesitas escribir `struct NombreStruct` cada vez que usas el tipo:

```c
struct Punto {
    float x, y;
};

struct Punto p1;                    // Siempre "struct Punto"
void mover(struct Punto *p);        // Siempre "struct Punto"
struct Punto crear(float x, float y); // Siempre "struct Punto"
```

Es verboso e incómodo.

## La solución: `typedef struct`

`typedef` crea un **alias** (nombre alternativo) para un tipo:

```c
typedef struct {
    float x, y;
} Punto;

Punto p1;                    // Limpio: solo "Punto"
void mover(Punto *p);        // Más legible
Punto crear(float x, float y);
```

## Dos patrones comunes

### Patrón 1: typedef con struct anónimo

```c
typedef struct {
    float x, y;
} Punto;
// El struct no tiene nombre propio, solo el alias "Punto"
```

### Patrón 2: typedef con struct nombrado

```c
typedef struct Punto {
    float x, y;
} Punto;
// El struct se llama "struct Punto" Y también "Punto"
// Necesario si el struct se referencia a sí mismo (listas enlazadas)
```

### ¿Cuándo necesitas el nombre del struct?

Cuando el struct contiene un puntero a sí mismo:

```c
typedef struct Nodo {
    int dato;
    struct Nodo *siguiente;  // Necesita "struct Nodo" aquí
} Nodo;                      // Después puedes usar "Nodo"
```

Si usas struct anónimo, no puedes hacer la auto-referencia.

## Convenciones de nombres

| Convención | Ejemplo | Usado en |
|-----------|---------|----------|
| PascalCase | `Punto`, `Vertice` | Código C propio |
| snake_case con sufijo | `punto_t`, `vertice_t` | POSIX, bibliotecas |
| Prefijo + PascalCase | `WGPUBuffer`, `VkDevice` | WebGPU, Vulkan |

WebGPU usa el prefijo `WGPU` para todos sus tipos:
```c
typedef struct WGPUBufferDescriptor { ... } WGPUBufferDescriptor;
```

## typedef para otros tipos

`typedef` no es solo para structs:

```c
typedef unsigned int uint;         // Alias para unsigned int
typedef int (*Comparador)(int, int); // Alias para puntero a función
typedef float Vec3[3];             // Alias para array de 3 floats
```

## ¿Por qué no usar typedef siempre?

Algunos proyectos (como el kernel de Linux) prefieren **no** usar typedef para structs, argumentando que `struct Punto` es más explícito sobre lo que es. Es una preferencia de estilo. En WebGPU y la mayoría de APIs modernas de C, se usa typedef extensivamente.
