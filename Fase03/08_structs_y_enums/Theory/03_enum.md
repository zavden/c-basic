# Enums: Constantes con Nombre

## ¿Qué es un enum?

Un `enum` define un conjunto de **constantes enteras con nombre**. En vez de usar números mágicos, usas nombres descriptivos:

```c
// MAL: ¿qué significa 0, 1, 2?
int estado = 0;
if (estado == 2) { ... }

// BIEN: nombres claros
typedef enum { IDLE, CORRIENDO, ERROR } Estado;
Estado estado = IDLE;
if (estado == ERROR) { ... }
```

## Declaración

```c
// Básico: valores automáticos (0, 1, 2, ...)
enum Color { ROJO, VERDE, AZUL };

// Con valores explícitos
enum Puerto { HTTP = 80, HTTPS = 443, SSH = 22 };

// Mixto: continúa desde el último valor asignado
enum Nivel { BAJO = 10, MEDIO, ALTO };  // MEDIO=11, ALTO=12

// Con typedef (lo más común)
typedef enum { NORTE, SUR, ESTE, OESTE } Direccion;
```

## Valores internos

Un enum es simplemente un `int` con nombres:

```c
typedef enum { ROJO, VERDE, AZUL } Color;

Color c = ROJO;
printf("%d\n", c);       // 0
printf("%d\n", VERDE);   // 1
printf("%d\n", AZUL);    // 2
printf("sizeof = %zu\n", sizeof(Color));  // 4 (sizeof(int))
```

## Casos de uso

### 1. Máquinas de estado

```c
typedef enum {
    ESTADO_MENU,
    ESTADO_JUGANDO,
    ESTADO_PAUSA,
    ESTADO_GAME_OVER
} EstadoJuego;

EstadoJuego estado = ESTADO_MENU;

switch (estado) {
    case ESTADO_MENU:     /* ... */ break;
    case ESTADO_JUGANDO:  /* ... */ break;
    case ESTADO_PAUSA:    /* ... */ break;
    case ESTADO_GAME_OVER:/* ... */ break;
}
```

### 2. Códigos de error

```c
typedef enum {
    OK = 0,
    ERROR_ARCHIVO = -1,
    ERROR_MEMORIA = -2,
    ERROR_PARAMETRO = -3
} CodigoError;
```

### 3. Flags/opciones (con potencias de 2)

```c
typedef enum {
    PERMISO_LEER    = 1,  // 0b001
    PERMISO_ESCRIBIR = 2, // 0b010
    PERMISO_EJECUTAR = 4  // 0b100
} Permiso;

int permisos = PERMISO_LEER | PERMISO_ESCRIBIR;  // 0b011 = 3
if (permisos & PERMISO_LEER) { /* puede leer */ }
```

## Comparación con Python

```python
# Python 3.4+
from enum import Enum

class Color(Enum):
    ROJO = 0
    VERDE = 1
    AZUL = 2
```

| Aspecto | Python `Enum` | C `enum` |
|---------|---------------|----------|
| Tipo | Clase con métodos | Entero disfrazado |
| Type safety | Sí (no mezcla con int) | No (es un int) |
| Iteración | `for c in Color:` | Manual |
| Nombre | `Color.ROJO.name` | No hay `.name` en C |

## Enums en WebGPU

WebGPU define decenas de enums para configurar el pipeline:

```c
typedef enum WGPUPrimitiveTopology {
    WGPUPrimitiveTopology_PointList = 0,
    WGPUPrimitiveTopology_LineList = 1,
    WGPUPrimitiveTopology_LineStrip = 2,
    WGPUPrimitiveTopology_TriangleList = 3,
    WGPUPrimitiveTopology_TriangleStrip = 4,
} WGPUPrimitiveTopology;
```
