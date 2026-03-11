# `&` y `*`: Los Dos Operadores Fundamentales de Punteros

## Los dos operadores son inversos

| Operador | Nombre | Qué hace | Ejemplo |
|----------|--------|----------|---------|
| `&` | "Dirección de" | Dado un valor, obtiene su dirección | `&x` → dirección donde vive `x` |
| `*` | "Desreferenciar" | Dada una dirección, obtiene el valor | `*ptr` → valor guardado en la dirección `ptr` |

Son **operaciones inversas**: `*(&x)` te devuelve `x`, y `&(*ptr)` te devuelve `ptr`.

## Declarar un puntero

Un puntero es una variable que guarda una **dirección de memoria**. Se declara poniendo `*` entre el tipo y el nombre:

```c
int x = 42;       // Variable normal: guarda un valor entero
int *ptr = &x;    // Puntero a int: guarda la DIRECCIÓN de x
```

Leemos `int *ptr` como: "ptr es un puntero que apunta a un `int`".

**Cuidado con la sintaxis:** El `*` en la declaración y el `*` al desreferenciar son cosas diferentes:
- `int *ptr = &x;` → El `*` dice que `ptr` es un puntero (declaración).
- `printf("%d", *ptr);` → El `*` lee el valor en la dirección guardada (desreferencia).

## Ejemplo visual paso a paso

```c
int x = 42;
int *ptr = &x;
```

```
RAM:
┌─────────┬───────────┐
│ x       │    42     │  ← dirección 0x1000
├─────────┼───────────┤
│ ptr     │  0x1000   │  ← dirección 0x1008 (guarda la dirección de x)
└─────────┴───────────┘
```

- `x` vale `42`.
- `&x` vale `0x1000` (la dirección de `x`).
- `ptr` vale `0x1000` (almacena la dirección de `x`).
- `*ptr` vale `42` (sigue la dirección y lee el valor: "ve a `0x1000` y léeme qué hay").

## Leer y escribir a través de un puntero

```c
int x = 42;
int *ptr = &x;

// LEER: *ptr lee el valor donde apunta
printf("%d\n", *ptr);  // Imprime 42

// ESCRIBIR: *ptr = valor modifica el dato donde apunta
*ptr = 100;
printf("%d\n", x);     // Imprime 100 (¡x cambió!)
```

Esto es **poderoso y peligroso**: a través de `ptr` puedes modificar `x` sin mencionarla directamente. Es lo que permite que las funciones modifiquen variables externas.

## Resumen visual

```
Variable:    int x = 42;
             ┌────┐
     x  ───► │ 42 │
             └────┘
             dirección: 0x1000

Puntero:     int *ptr = &x;
             ┌────────┐
   ptr  ───► │ 0x1000 │ ───────► sigue la flecha ───► llega a x (42)
             └────────┘
             dirección: 0x1008

&x   = 0x1000  (dirección de x)
ptr  = 0x1000  (el puntero guarda esa dirección)
*ptr = 42      (desreferenciar = seguir la flecha = leer el valor)
```
