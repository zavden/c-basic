# `switch`: Selección por Constante Entera

## ¿Qué es `switch`?

Es una estructura para comparar una variable contra múltiples **valores constantes enteros**. Es el equivalente limitado del `match` de Python 3.10+, pero más rápido porque el compilador puede optimizarlo con una tabla de saltos.

```c
switch (opcion) {
    case 1:
        printf("Opción 1\n");
        break;
    case 2:
        printf("Opción 2\n");
        break;
    case 3:
        printf("Opción 3\n");
        break;
    default:
        printf("Opción no válida\n");
        break;
}
```

## Reglas de `switch`

1. La expresión dentro de `switch()` debe ser un **entero** (o algo que se evalúe como entero: `int`, `char`, `enum`). No puedes usar `float`, `double` ni strings.
2. Cada `case` debe ser una **constante literal** (`1`, `'A'`, etc.), no una variable.
3. `default` es opcional pero recomendado: captura cualquier valor no listado.

## La gran trampa: el `fallthrough`

Si **olvidas el `break`**, la ejecución "cae" al siguiente `case` sin verificar la condición. Esto es un comportamiento heredado del lenguaje ensamblador y es la fuente de bugs más común con `switch`:

```c
int x = 1;
switch (x) {
    case 1:
        printf("Uno\n");
        // ¡Sin break! Cae al case 2...
    case 2:
        printf("Dos\n");
        // ¡Sin break! Cae al case 3...
    case 3:
        printf("Tres\n");
        break;
}
// Imprime: Uno, Dos, Tres (¡los tres!)
```

**Regla:** Pon `break` en CADA `case` a menos que intencionalmente quieras el fallthrough (raro, y si lo haces, pon un comentario `// fallthrough`).

## `switch` con `char`

Como `char` es internamente un entero (su código ASCII), puedes usarlo en `switch`:

```c
char letra = 'B';
switch (letra) {
    case 'A':
        printf("Es la A\n");
        break;
    case 'B':
        printf("Es la B\n");
        break;
    default:
        printf("Otra letra\n");
        break;
}
```

## ¿Cuándo usar `switch` vs `if-else`?

- **`switch`**: Cuando comparas una variable contra muchos valores constantes fijos (menús, códigos de estado, enums).
- **`if-else`**: Cuando las condiciones son rangos (`x > 10`), expresiones complejas, o involucran múltiples variables.
