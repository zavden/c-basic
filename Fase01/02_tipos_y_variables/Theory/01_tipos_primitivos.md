# Tipos Primitivos en C

En Python, puedes escribir `x = 42` y luego `x = "hola"` sin problema. Python decide el tipo por ti en tiempo de ejecución. En C, **tú** le dices al compilador exactamente qué tipo de dato va a guardar cada variable, y eso no puede cambiar jamás.

## ¿Por qué importa el tipo?

Cada tipo ocupa un número fijo de **bytes** en la RAM. El compilador necesita saber cuántos bytes reservar antes de que el programa corra. Esto es lo que hace a C rápido: no pierde tiempo adivinando.

## Los tipos fundamentales

| Tipo | Qué guarda | Tamaño típico | Rango aproximado |
|------|-----------|----------------|-------------------|
| `char` | Un carácter ASCII (o un entero pequeño) | 1 byte | -128 a 127 |
| `int` | Entero con signo | 4 bytes | ±2 mil millones |
| `long` | Entero más grande | 8 bytes (en Linux 64-bit) | ±9.2 × 10¹⁸ |
| `float` | Decimal de precisión simple | 4 bytes | ~7 dígitos significativos |
| `double` | Decimal de precisión doble | 8 bytes | ~15 dígitos significativos |
| `_Bool` | Verdadero (1) o falso (0) | 1 byte | 0 o 1 |

## Declaración vs. Asignación

```c
int edad;          // Declaración: reservo 4 bytes, pero el valor es BASURA
edad = 25;         // Asignación: ahora esos 4 bytes contienen 25

int nivel = 10;    // Declaración + asignación en una sola línea (recomendado)
```

**Peligro que no existe en Python:** Si declaras `int edad;` y luego haces `printf("%d", edad)` sin asignarle nada, C **no te detendrá**. Imprimirá lo que sea que había en esa celda de RAM (basura). Python te daría un `NameError`.

## Signed vs. Unsigned

Por defecto, `int` puede guardar números negativos (usa 1 bit para el signo). Si sabes que nunca necesitarás negativos, puedes usar `unsigned`:

```c
unsigned int contador = 0;   // Solo valores 0 a ~4.2 mil millones
int temperatura = -15;       // Necesita signo, usa int normal
```

## El operador `sizeof`

`sizeof` le pregunta al compilador cuántos bytes ocupa un tipo o una variable. No es una función, es un operador que se resuelve en **tiempo de compilación**:

```c
printf("Un int ocupa %zu bytes\n", sizeof(int));      // 4
printf("Un double ocupa %zu bytes\n", sizeof(double)); // 8
```

El especificador `%zu` se usa para imprimir el resultado de `sizeof` (que es de tipo `size_t`).
