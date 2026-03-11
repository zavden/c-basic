# La Memoria RAM: El Mapa de Celdas

## ¿Qué es la memoria para un programa en C?

Imagina la RAM como un edificio enorme de departamentos numerados. Cada departamento tiene:
- Una **dirección** única (un número hexadecimal como `0x7ffd3a20`).
- Un **contenido** (los bytes que almacena).

Cuando escribes `int x = 42;` en C, estás pidiendo al sistema operativo un departamento de 4 bytes (porque `int` = 4 bytes) y guardando el valor `42` dentro.

```
Dirección (hex)  │ Contenido     │ Variable
─────────────────┼───────────────┼──────────
0x7ffd3a20       │ 42            │ int x
0x7ffd3a24       │ 3.14...       │ double pi
0x7ffd3a2c       │ 0x7ffd3a20    │ int *ptr  ← ¡guarda una DIRECCIÓN!
```

## ¿Por qué importa esto?

En Python, **nunca** piensas en direcciones. Escribes `x = 42` y Python maneja todo internamente. No sabes (ni necesitas saber) dónde está `x` en la RAM.

En C, **puedes y a veces necesitas** saber la dirección exacta de una variable. Esto es lo que permite:
- Modificar variables desde funciones (paso por referencia).
- Trabajar con arrays eficientemente.
- Enviar datos a la GPU (WebGPU necesita saber dónde están los bytes en RAM).
- Gestionar memoria manualmente con `malloc`/`free`.

## El operador `&` — "Dame la dirección"

El operador `&` puesto antes de una variable te da su dirección de memoria:

```c
int x = 42;
printf("Valor de x: %d\n", x);      // 42
printf("Dirección de x: %p\n", &x); // 0x7ffd3a20 (varía cada ejecución)
```

`%p` es el especificador de formato para imprimir direcciones (punteros). La dirección cambia cada vez que ejecutas el programa porque el sistema operativo asigna posiciones distintas por seguridad (ASLR).

## Modelo mental: la caja y la etiqueta

Piensa así:
- La **variable** es una caja con un valor dentro.
- El **nombre** (`x`, `edad`) es la etiqueta pegada a la caja.
- La **dirección** (`&x`) es el número de pasillo y estante donde está esa caja en el almacén.
- Un **puntero** es una caja especial cuyo contenido no es un número normal, sino la **dirección de otra caja**.

Este último concepto es el corazón de todo este módulo.

## Tamaños y alineación

Los datos no se guardan de cualquier manera. El compilador alinea las variables en direcciones múltiplos de su tamaño para que el procesador las lea eficientemente:

```
int (4 bytes)    → dirección múltiplo de 4: 0x...00, 0x...04, 0x...08
double (8 bytes) → dirección múltiplo de 8: 0x...00, 0x...08, 0x...10
char (1 byte)    → cualquier dirección
```

No necesitas memorizar esto ahora, pero explica por qué a veces ves "huecos" entre variables cuando inspeccionas la memoria.
