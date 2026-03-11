# Operadores Bit a Bit (Bitwise)

Estos operadores trabajan directamente con los **bits individuales** (los 0s y 1s) dentro de un número entero. En Python existen (`&`, `|`, `^`, `~`, `<<`, `>>`), pero casi nadie los usa. En C y en programación de GPU, son **fundamentales**.

## ¿Por qué importan?

En WebGPU, las opciones de configuración se codifican como **flags** (banderas) dentro de un solo número entero. Cada bit individual representa una opción activada o desactivada:

```c
// Ejemplo real de WebGPU: combinando opciones con OR bit a bit
WGPUBufferUsage usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
```

## Representación binaria

Para entender los operadores, necesitas pensar en binario:

```
Decimal  5 = Binario 0101
Decimal  3 = Binario 0011
Decimal 12 = Binario 1100
```

## Los operadores

### AND bit a bit: `&`
Compara cada bit: el resultado es `1` solo si **ambos** bits son `1`:

```
  0101  (5)
& 0011  (3)
------
  0001  (1)
```

**Uso principal:** Comprobar si un bit específico está activado (máscara).

### OR bit a bit: `|`
El resultado es `1` si **al menos uno** de los bits es `1`:

```
  0101  (5)
| 0011  (3)
------
  0111  (7)
```

**Uso principal:** Activar bits / combinar flags.

### XOR bit a bit: `^`
El resultado es `1` si los bits son **diferentes**:

```
  0101  (5)
^ 0011  (3)
------
  0110  (6)
```

**Uso principal:** Invertir bits selectivamente, intercambiar valores sin variable temporal.

### NOT bit a bit: `~`
Invierte **todos** los bits:

```
~ 0101  (5)
------
  1010  (en uint8_t sería 250)
```

### Shift izquierdo: `<<`
Mueve todos los bits hacia la izquierda `n` posiciones, rellenando con ceros. Equivale a multiplicar por 2ⁿ:

```c
int x = 1;       // 0001
int y = x << 3;  // 1000 = 8 (equivale a 1 * 2³)
```

### Shift derecho: `>>`
Mueve todos los bits hacia la derecha `n` posiciones. Equivale a dividir entre 2ⁿ:

```c
int x = 8;       // 1000
int y = x >> 2;  // 0010 = 2 (equivale a 8 / 2²)
```

## Patrón de flags con bits

Este es el patrón que verás constantemente en APIs como WebGPU:

```c
#define PERMISO_LEER    (1 << 0)  // 0001 = 1
#define PERMISO_ESCRIBIR (1 << 1) // 0010 = 2
#define PERMISO_EJECUTAR (1 << 2) // 0100 = 4

// Combinar permisos con OR
int permisos = PERMISO_LEER | PERMISO_EJECUTAR;  // 0101 = 5

// Verificar un permiso con AND
if (permisos & PERMISO_LEER) {
    printf("Tiene permiso de lectura\n");
}
```

Cada flag ocupa un solo bit. Se pueden combinar múltiples flags en un solo `int` sin que se interfieran.
