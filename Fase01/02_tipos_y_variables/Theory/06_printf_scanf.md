# `printf` y `scanf`: Entrada/Salida Formateada

## `printf` — Imprimir con formato

Ya conoces `printf` del módulo anterior. Ahora vamos a profundizar en los **especificadores de formato**, que le dicen a `printf` qué tipo de dato viene y cómo imprimirlo.

### Especificadores principales

| Especificador | Tipo esperado | Ejemplo | Salida |
|---------------|---------------|---------|--------|
| `%d` | `int` | `printf("%d", 42)` | `42` |
| `%u` | `unsigned int` | `printf("%u", 42u)` | `42` |
| `%ld` | `long` | `printf("%ld", 100000L)` | `100000` |
| `%f` | `float` / `double` | `printf("%f", 3.14)` | `3.140000` |
| `%e` | `float` / `double` (notación científica) | `printf("%e", 0.001)` | `1.000000e-03` |
| `%c` | `char` (un carácter) | `printf("%c", 'A')` | `A` |
| `%s` | `char*` (string) | `printf("%s", "hola")` | `hola` |
| `%p` | Puntero (dirección de memoria) | `printf("%p", &x)` | `0x7fff...` |
| `%zu` | `size_t` (resultado de `sizeof`) | `printf("%zu", sizeof(int))` | `4` |
| `%x` | `int` en hexadecimal | `printf("%x", 255)` | `ff` |

### Controlando el formato de decimales

```c
printf("%.2f\n", 3.14159);    // "3.14"     (2 decimales)
printf("%.0f\n", 3.14159);    // "3"        (sin decimales)
printf("%10.2f\n", 3.14);     // "      3.14" (ancho mínimo 10, alineado a la derecha)
printf("%-10.2f|\n", 3.14);   // "3.14      |" (alineado a la izquierda)
```

### Peligro: tipo incorrecto

Si le dices a `printf` que el dato es un `%d` pero le pasas un `float`, el resultado es **basura**. C no verifica esto por ti en tiempo de ejecución (el flag `-Wall` sí te avisa en tiempo de compilación):

```c
float pi = 3.14;
printf("%d\n", pi);   // ¡BASURA! Le dijiste que espere un int
printf("%f\n", pi);   // Correcto: 3.140000
```

## `scanf` — Leer datos del teclado

`scanf` es la contraparte de `printf`: lee datos del teclado y los guarda en variables. En Python usarías `input()`. La diferencia clave es que `scanf` necesita saber **qué tipo** leer y **dónde guardarlo**:

```c
int edad;
printf("Escribe tu edad: ");
scanf("%d", &edad);   // Lee un entero del teclado y lo guarda en 'edad'
```

### ¿Qué es el `&` en `scanf`?

El `&` obtiene la **dirección de memoria** de la variable. `scanf` necesita saber *dónde* en la RAM guardar el dato que leyó. Sin el `&`, `scanf` no sabría dónde escribir y el programa crashearía.

Esto es un adelanto de los **punteros** que veremos en la Fase 2. Por ahora, la regla es simple: **siempre pon `&` antes de la variable en `scanf`** (excepto con strings, que ya son direcciones).

```c
int a;
float b;
printf("Escribe un entero y un decimal: ");
scanf("%d %f", &a, &b);   // Lee ambos separados por espacio
```

### Trampas de `scanf`

1. Si el usuario escribe texto cuando esperabas un número, `scanf` falla silenciosamente y la variable queda sin cambiar.
2. `scanf` deja el carácter `\n` (Enter) en el buffer de entrada, lo cual puede causar problemas al mezclar `scanf` con `fgets`.
3. `scanf` con `%s` es **peligroso** porque no limita cuántos caracteres lee (posible buffer overflow). Por ahora lo usaremos solo para números.
