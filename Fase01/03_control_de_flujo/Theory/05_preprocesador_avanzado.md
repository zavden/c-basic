# El Preprocesador en Detalle

El preprocesador es un programa que se ejecuta **antes** del compilador. Busca líneas que empiezan con `#` y las procesa como texto plano (copiar, pegar, reemplazar). No entiende C; solo manipula texto.

## `#define` — Macros simples (constantes)

Ya vimos esto en el módulo anterior:

```c
#define MAX_VIDAS 3
#define PI 3.14159
```

El preprocesador reemplaza literalmente cada aparición de `MAX_VIDAS` por `3` antes de compilar. No hay tipo, no hay punto y coma.

## `#define` — Macros con parámetros

Puedes crear macros que parecen funciones:

```c
#define CUADRADO(x) ((x) * (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

int resultado = CUADRADO(5);    // Se expande a: ((5) * (5)) = 25
int mayor = MAX(10, 20);        // Se expande a: ((10) > (20) ? (10) : (20)) = 20
```

### ¿Por qué tantos paréntesis?

Sin paréntesis, las macros se rompen con expresiones:

```c
#define CUADRADO_MAL(x) x * x

int r = CUADRADO_MAL(2 + 3);
// Se expande a: 2 + 3 * 2 + 3 = 2 + 6 + 3 = 11 (¡no 25!)

// Con paréntesis:
#define CUADRADO(x) ((x) * (x))
int r = CUADRADO(2 + 3);
// Se expande a: ((2 + 3) * (2 + 3)) = 25 ✓
```

**Regla:** Siempre pon paréntesis alrededor de cada parámetro y alrededor de toda la expresión.

## Compilación condicional: `#ifdef`, `#ifndef`, `#endif`

Permiten incluir o excluir código según si un símbolo está definido:

```c
#define DEBUG

#ifdef DEBUG
    printf("Variable x = %d\n", x);  // Solo se compila si DEBUG está definido
#endif
```

Esto es útil para:
- Activar/desactivar mensajes de depuración sin borrar código.
- Código específico por plataforma (Linux vs Windows).
- Include guards en headers (lo veremos a continuación).

También puedes definir macros desde la línea de comandos:
```bash
gcc -DDEBUG programa.c -o programa   # Define DEBUG desde fuera del código
```

## `#ifndef` — "Si NO está definido"

Es el inverso de `#ifdef`. Se usa principalmente para los **include guards**:

```c
#ifndef MI_HEADER_H    // Si MI_HEADER_H NO está definido...
#define MI_HEADER_H    // ...definirlo para que no se incluya dos veces

// Declaraciones del header

#endif                 // Fin del bloque condicional
```

Esto previene que un header se incluya múltiples veces en la misma compilación, lo cual causaría errores de "redefinición".
