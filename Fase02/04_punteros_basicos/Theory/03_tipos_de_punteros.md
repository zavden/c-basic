# Tipos de Punteros: `int*`, `char*`, `void*`

## ¿Por qué un puntero tiene tipo?

Una dirección de memoria es solo un número (ej. `0x1000`). Entonces, ¿por qué no basta con un "puntero genérico"?

Porque el compilador necesita saber **cuántos bytes leer** cuando desreferencias el puntero:

| Tipo de puntero | Al desreferenciar, lee... |
|-----------------|--------------------------|
| `char *ptr` | 1 byte a partir de `ptr` |
| `int *ptr` | 4 bytes a partir de `ptr` |
| `float *ptr` | 4 bytes a partir de `ptr` |
| `double *ptr` | 8 bytes a partir de `ptr` |

Si tuvieras un puntero sin tipo y apuntara a la dirección `0x1000`, ¿debería leer 1 byte, 4 bytes u 8 bytes? El tipo del puntero resuelve esa ambigüedad.

## Cada tipo de puntero apunta a su tipo

```c
int entero = 42;
float decimal = 3.14f;
char letra = 'A';

int   *ptr_int   = &entero;    // Correcto: int* apunta a int
float *ptr_float = &decimal;   // Correcto: float* apunta a float
char  *ptr_char  = &letra;     // Correcto: char* apunta a char

// int *ptr_mal = &decimal;    // WARNING: tipos incompatibles
```

Mezclar tipos de punteros es un error lógico. GCC con `-Wall` te avisará.

## Tamaño del puntero en sí

Independientemente del tipo al que apunten, **todos los punteros tienen el mismo tamaño** en una plataforma dada. En un sistema de 64 bits (como tu Debian):

```c
sizeof(int*)    == 8  // 8 bytes (64 bits para guardar la dirección)
sizeof(char*)   == 8
sizeof(double*) == 8
sizeof(void*)   == 8
```

El tipo del puntero no afecta su tamaño, sino **cómo interpreta los datos** al desreferenciar.

## `void*` — El puntero genérico

`void*` es un puntero que puede apuntar a **cualquier tipo**, pero **no se puede desreferenciar directamente** (porque el compilador no sabe cuántos bytes leer):

```c
int x = 42;
void *generico = &x;       // OK: void* acepta cualquier dirección

// printf("%d", *generico); // ERROR: no puedes desreferenciar void*

// Necesitas hacer CAST al tipo correcto primero:
printf("%d", *(int *)generico);  // OK: le dices "trata esto como int*"
```

`void*` se usa en funciones genéricas como `malloc()` (que devuelve `void*` porque no sabe qué tipo vas a guardar) y en callbacks de APIs como WebGPU.

## La aritmética depende del tipo

Cuando sumas 1 a un puntero, el compilador avanza **tantos bytes como el tamaño del tipo**:

```c
int arr[3] = {10, 20, 30};
int *ptr = arr;  // ptr apunta al primer elemento

// ptr + 1 NO avanza 1 byte, avanza sizeof(int) = 4 bytes
printf("%d\n", *(ptr + 0));  // 10
printf("%d\n", *(ptr + 1));  // 20 (avanzó 4 bytes, no 1)
printf("%d\n", *(ptr + 2));  // 30
```

Si el puntero fuera `char*`, `ptr + 1` avanzaría solo 1 byte. Esto es por qué el tipo del puntero importa para la aritmética.
