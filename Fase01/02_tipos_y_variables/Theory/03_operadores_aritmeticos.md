# Operadores Aritméticos

Los operadores básicos de C son casi idénticos a los de Python, con algunas trampas importantes.

## Operadores básicos

| Operador | Operación | Ejemplo | Resultado |
|----------|-----------|---------|-----------|
| `+` | Suma | `5 + 3` | `8` |
| `-` | Resta | `5 - 3` | `2` |
| `*` | Multiplicación | `5 * 3` | `15` |
| `/` | División | `7 / 2` | `3` (¡no 3.5!) |
| `%` | Módulo (resto) | `7 % 2` | `1` |

## La trampa de la división entera

En Python 3, `7 / 2` da `3.5`. En C, si **ambos** operandos son enteros, la división es **entera** (trunca el decimal):

```c
int a = 7 / 2;       // a = 3, NO 3.5
double b = 7.0 / 2;  // b = 3.5 (uno de los dos es decimal, así que el resultado es decimal)
double c = 7 / 2;    // c = 3.0 (¡primero divide enteros = 3, luego guarda 3.0 en double!)
```

La última línea es una trampa clásica: la división se hace **antes** de asignarse al `double`.

## El operador módulo `%`

Devuelve el **resto** de la división entera. Solo funciona con enteros (no con `float`/`double`):

```c
int resto = 10 % 3;   // resto = 1 (porque 10 = 3*3 + 1)
int par = 8 % 2;      // par = 0 (8 es divisible entre 2)
```

Con números negativos, el comportamiento puede variar entre plataformas. Evita usar `%` con negativos hasta que lo entiendas bien.

## Incremento y Decremento: `++` y `--`

Estos operadores no existen en Python. Son atajos para sumar o restar 1:

```c
int x = 5;
x++;    // x ahora vale 6 (equivale a x = x + 1)
x--;    // x vuelve a 5 (equivale a x = x - 1)
```

### Pre vs. Post: `++x` vs `x++`

La diferencia importa cuando los usas **dentro** de una expresión:
- `++x` (prefijo): Incrementa **primero**, luego devuelve el valor nuevo.
- `x++` (postfijo): Devuelve el valor actual **primero**, luego incrementa.

```c
int x = 5;
int a = ++x;  // x sube a 6, luego a = 6
int b = x++;  // b = 6 (el valor actual), luego x sube a 7
```

**Consejo:** Mientras seas principiante, usa `x++` y `x--` solos en su propia línea, nunca dentro de expresiones complejas. Así evitas confusiones.

## Operadores de asignación compuesta

Son atajos que combinan una operación con la asignación:

```c
x += 3;   // Equivale a: x = x + 3
x -= 2;   // Equivale a: x = x - 2
x *= 4;   // Equivale a: x = x * 4
x /= 2;   // Equivale a: x = x / 2
x %= 5;   // Equivale a: x = x % 5
```

Estos sí existen en Python y funcionan exactamente igual.
