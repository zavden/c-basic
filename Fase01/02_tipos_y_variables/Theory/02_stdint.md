# `<stdint.h>`: Tipos con Tamaño Garantizado

## El problema

Dijimos que `int` ocupa "típicamente" 4 bytes. Pero el estándar de C solo garantiza que `int` tiene **al menos** 16 bits (2 bytes). En algunas plataformas embebidas, `int` podría ser de 2 bytes; en otras, de 4. Esto significa que un programa que asume `int = 4 bytes` podría romperse silenciosamente en otra máquina.

En Python esto no pasa porque los enteros tienen precisión arbitraria (`x = 2**1000` funciona sin problema). En C, cada tipo tiene un límite fijo.

## La solución: `<stdint.h>`

La cabecera `<stdint.h>` (disponible desde C99) define tipos cuyo tamaño en bits está **garantizado** por el nombre:

| Tipo | Tamaño exacto | Rango |
|------|---------------|-------|
| `int8_t` | 1 byte (8 bits) | -128 a 127 |
| `uint8_t` | 1 byte (8 bits) | 0 a 255 |
| `int16_t` | 2 bytes (16 bits) | -32,768 a 32,767 |
| `uint16_t` | 2 bytes (16 bits) | 0 a 65,535 |
| `int32_t` | 4 bytes (32 bits) | ±2.1 mil millones |
| `uint32_t` | 4 bytes (32 bits) | 0 a ~4.2 mil millones |
| `int64_t` | 8 bytes (64 bits) | ±9.2 × 10¹⁸ |
| `uint64_t` | 8 bytes (64 bits) | 0 a ~1.8 × 10¹⁹ |

La `u` significa `unsigned` (sin signo, solo positivos). El número indica los bits exactos.

## ¿Por qué es CRÍTICO para WebAssembly y WebGPU?

WebAssembly define su memoria como un array lineal de bytes. Cuando le pasas datos a la GPU o a un módulo Wasm, necesitas saber **exactamente** cuántos bytes ocupa cada dato:

```c
#include <stdint.h>

// Buffer de colores RGBA: 4 bytes por píxel, siempre, en toda plataforma
uint8_t pixel_rojo[4] = {255, 0, 0, 255};  // R=255, G=0, B=0, A=255

// Índices de vértices para la GPU: siempre 32 bits
uint32_t indices[] = {0, 1, 2, 2, 3, 0};
```

Si usaras `int` en vez de `uint32_t`, tu programa podría compilar perfecto en tu Debian de 64 bits pero fallar al enviar datos a la GPU en otra plataforma donde `int` sea de 2 bytes.

## Regla práctica

- Usa `int` para contadores simples y variables locales donde la portabilidad no importa.
- Usa `int32_t`, `uint8_t`, etc. cuando el tamaño exacto **importa**: buffers, protocolos de red, datos binarios, comunicación con GPU/Wasm.
