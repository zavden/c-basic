# Tipos de Punteros: `int*`, `char*`, `void*` - Guía Completa y Detallada

## ¿Por qué un puntero tiene tipo? - La razón fundamental

Una dirección de memoria es solo un número (ej. `0x1000`). Entonces, ¿por qué no basta con un "puntero genérico"?

Porque el compilador necesita saber **cuántos bytes leer** cuando desreferencias el puntero:

| Tipo de puntero | Al desreferenciar, lee... | Tamaño en bytes | Aplicación |
|-----------------|--------------------------|-----------------|------------|
| `char *ptr` | 1 byte a partir de `ptr` | 1 byte | Caracteres, strings, datos binarios |
| `int *ptr` | 4 bytes a partir de `ptr` | 4 bytes | Números enteros |
| `float *ptr` | 4 bytes a partir de `ptr` | 4 bytes | Números decimales de precisión simple |
| `double *ptr` | 8 bytes a partir de `ptr` | 8 bytes | Números decimales de alta precisión |
| `long *ptr` | 8 bytes a partir de `ptr` | 8 bytes | Enteros grandes (64-bit) |
| `short *ptr` | 2 bytes a partir de `ptr` | 2 bytes | Enteros pequeños |

Si tuvieras un puntero sin tipo y apuntara a la dirección `0x1000`, ¿debería leer 1 byte, 4 bytes u 8 bytes? El tipo del puntero resuelve esa ambigüedad.

### Visualización en memoria

```
Dirección:    0x1000    0x1001    0x1002    0x1003    0x1004    0x1005    0x1006    0x1007
Contenido:   [  2A   ][  00   ][  00   ][  00   ][  1F  ][  85  ][  EB  ][  51  ]

char *ptr:    ↑─────── Solo lee este byte (0x2A = 42)
int *ptr:     ↑─────────────────── Lee estos 4 bytes (0x0000002A = 42)
double *ptr:  ↑───────────────────────────────────── Lee estos 8 bytes
```

## Cada tipo de puntero apunta a su tipo - La regla de compatibilidad

```c
int entero = 42;
float decimal = 3.14f;
char letra = 'A';

int   *ptr_int   = &entero;    // Correcto: int* apunta a int
float *ptr_float = &decimal;   // Correcto: float* apunta a float
char  *ptr_char  = &letra;     // Correcto: char* apunta a char

// int *ptr_mal = &decimal;    // WARNING: tipos incompatibles
// *ptr_mal = 100;            // ¡Corromperías los datos!
```

### ¿Qué pasa si mezclas tipos?

```c
float pi = 3.14159f;
int *ptr_int = (int*)&pi;  // Cast forzado - ¡Peligroso!

printf("%f\n", pi);           // 3.14159
printf("%d\n", *ptr_int);    // 1078530014 (¡bits interpretados como int!)
*ptr_int = 42;                 // ¡Escribiste un int donde había un float!
printf("%f\n", pi);           // 0.000000 (¡datos corrompidos!)
```

Mezclar tipos de punteros es un error lógico. GCC con `-Wall` te avisará.

## Tamaño del puntero en sí - La verdad sobre las direcciones

Independientemente del tipo al que apunten, **todos los punteros tienen el mismo tamaño** en una plataforma dada. En un sistema de 64 bits (como tu Debian):

```c
#include <stdio.h>

int main() {
    printf("sizeof(int*)    = %zu bytes\n", sizeof(int*));    // 8 bytes
    printf("sizeof(char*)   = %zu bytes\n", sizeof(char*));   // 8 bytes
    printf("sizeof(double*) = %zu bytes\n", sizeof(double*)); // 8 bytes
    printf("sizeof(void*)   = %zu bytes\n", sizeof(void*));   // 8 bytes
    printf("sizeof(float**) = %zu bytes\n", sizeof(float**)); // 8 bytes
    
    return 0;
}
```

### ¿Por qué todos tienen el mismo tamaño?

Porque **todos los punteros almacenan direcciones de memoria**, y en un sistema de 64 bits, las direcciones necesitan 64 bits (8 bytes) para representar toda la memoria direccionable.

El tipo del puntero no afecta su tamaño, sino **cómo interpreta los datos** al desreferenciar.

## `void*` — El puntero genérico universal

`void*` es un puntero que puede apuntar a **cualquier tipo**, pero **no se puede desreferenciar directamente** (porque el compilador no sabe cuántos bytes leer):

```c
int x = 42;
double y = 3.14159;
void *generico = &x;       // OK: void* acepta cualquier dirección

generico = &y;             // OK: puede cambiar a otro tipo

// printf("%d", *generico); // ERROR: no puedes desreferenciar void*

// Necesitas hacer CAST al tipo correcto primero:
printf("%d", *(int *)generico);  // OK: le dices "trata esto como int*"
```

### Ventajas de void*

1. **Genericidad**: Funciones que trabajan con cualquier tipo de datos
2. **Flexibilidad**: APIs que no conocen el tipo de datos del usuario
3. **Portabilidad**: Código reutilizable para diferentes tipos

### Casos de uso comunes

```c
// malloc() devuelve void* porque no sabe qué tipo vas a guardar
int *arr = (int*)malloc(10 * sizeof(int));

// Funciones genéricas como qsort()
void qsort(void *base, size_t nmemb, size_t size, 
           int (*compar)(const void *, const void *));

// Callbacks y handlers genéricos
typedef void (*Callback)(void *data);
```

## La aritmética depende del tipo - El secreto de los punteros

Cuando sumas 1 a un puntero, el compilador avanza **tantos bytes como el tamaño del tipo**:

```c
int arr[3] = {10, 20, 30};
int *ptr = arr;  // ptr apunta al primer elemento

// ptr + 1 NO avanza 1 byte, avanza sizeof(int) = 4 bytes
printf("%d\n", *(ptr + 0));  // 10
printf("%d\n", *(ptr + 1));  // 20 (avanzó 4 bytes, no 1)
printf("%d\n", *(ptr + 2));  // 30
```

### Demostración con diferentes tipos

```c
#include <stdio.h>

int main() {
    int int_arr[3] = {10, 20, 30};
    char char_arr[6] = "Hola";
    double double_arr[3] = {1.1, 2.2, 3.3};
    
    int *int_ptr = int_arr;
    char *char_ptr = char_arr;
    double *double_ptr = double_arr;
    
    printf("=== Aritmética de punteros ===\n");
    
    // int: sizeof(int) = 4 bytes
    printf("int_ptr = %p, int_ptr + 1 = %p (diferencia: %zu bytes)\n", 
           (void*)int_ptr, (void*)(int_ptr + 1), 
           (size_t)((char*)(int_ptr + 1) - (char*)int_ptr));
    
    // char: sizeof(char) = 1 byte
    printf("char_ptr = %p, char_ptr + 1 = %p (diferencia: %zu bytes)\n", 
           (void*)char_ptr, (void*)(char_ptr + 1),
           (size_t)((char*)(char_ptr + 1) - (char*)char_ptr));
    
    // double: sizeof(double) = 8 bytes
    printf("double_ptr = %p, double_ptr + 1 = %p (diferencia: %zu bytes)\n", 
           (void*)double_ptr, (void*)(double_ptr + 1),
           (size_t)((char*)(double_ptr + 1) - (char*)double_ptr));
    
    return 0;
}
```

### Salida típica:
```
int_ptr = 0x7ffd3a20, int_ptr + 1 = 0x7ffd3a24 (diferencia: 4 bytes)
char_ptr = 0x7ffd3a30, char_ptr + 1 = 0x7ffd3a31 (diferencia: 1 bytes)
double_ptr = 0x7ffd3a40, double_ptr + 1 = 0x7ffd3a48 (diferencia: 8 bytes)
```

## Tipos de punteros y casting - Conversión segura vs insegura

### Casting implícito (automático)

```c
void *vptr;
int *iptr;

vptr = iptr;  // OK: cualquier puntero puede convertirse a void*
```

### Casting explícito (manual)

```c
void *vptr = malloc(sizeof(int));
int *iptr = (int*)vptr;  // Necesitas cast explícito
```

### Casting peligroso entre tipos incompatibles

```c
float f = 3.14f;
int *dangerous = (int*)&f;  // Cast forzado - ¡Evita esto!
```

## Punteros a estructuras - Trabajando con datos complejos

```c
typedef struct {
    int id;
    char nombre[50];
    float salario;
} Empleado;

Empleado emp = {1, "Juan", 50000.0f};
Empleado *ptr_emp = &emp;

// Acceso a miembros a través del puntero
printf("ID: %d\n", ptr_emp->id);           // Nota: -> en lugar de .
printf("Nombre: %s\n", ptr_emp->nombre);
printf("Salario: %.2f\n", ptr_emp->salario);

// También puedes usar desreferencia + punto
printf("ID: %d\n", (*ptr_emp).id);
```

## Punteros a punteros - Múltiples niveles de indirección

```c
int x = 42;
int *ptr = &x;      // Puntero a int
int **ptr_ptr = &ptr; // Puntero a puntero a int

printf("x = %d\n", x);           // 42 (acceso directo)
printf("x = %d\n", *ptr);         // 42 (1 nivel de indirección)
printf("x = %d\n", **ptr_ptr);   // 42 (2 niveles de indirección)
```

## Punteros a funciones - Llamadas dinámicas

```c
#include <stdio.h>

int sumar(int a, int b) {
    return a + b;
}

int restar(int a, int b) {
    return a - b;
}

int main() {
    // Declaración de puntero a función
    int (*operacion)(int, int);
    
    // Asignar función al puntero
    operacion = sumar;
    printf("5 + 3 = %d\n", operacion(5, 3));  // 8
    
    // Cambiar a otra función
    operacion = restar;
    printf("5 - 3 = %d\n", operacion(5, 3));  // 2
    
    return 0;
}
```

## Errores comunes con tipos de punteros

### 1. Mezclar tipos incompatibles

```c
float f = 3.14f;
int *ptr = &f;  // ERROR: tipos incompatibles
```

### 2. Olvidar el cast con void*

```c
void *vptr = malloc(sizeof(int));
*ptr = 42;  // ERROR: no puedes desreferenciar void*
```

### 3. Confundir tamaño del puntero con tamaño del tipo

```c
int *ptr;
printf("%zu\n", sizeof(ptr));    // 8 bytes (tamaño del puntero)
printf("%zu\n", sizeof(*ptr));   // 4 bytes (tamaño del int apuntado)
```

### 4. Aritmética de punteros con tipos incompatibles

```c
int arr[10];
char *ptr = (char*)arr;  // Cast peligroso
*(ptr + 1) = 'A';        // ¡Sobrescribes solo 1 byte del int!
```

## Reglas de oro para tipos de punteros

1. **Usa el tipo correcto**: `int*` para enteros, `char*` para caracteres, etc.
2. **Evita casts forzados** entre tipos incompatibles
3. **Recuerda la aritmética**: `ptr + 1` avanza `sizeof(tipo)` bytes
4. **Con void***: Siempre cast al tipo correcto antes de usar
5. **Verifica compatibilidad**: El compilador te avisará con `-Wall`

## Conclusión

Los tipos de punteros no son una molestia arbitraria: son esenciales para:
- **Seguridad de tipos**: Evitar interpretaciones incorrectas de datos
- **Aritmética correcta**: Avanzar el número correcto de bytes
- **Optimización**: El compilador puede generar código más eficiente
- **Claridad**: Hace el código más legible y mantenible

Entender los diferentes tipos de punteros y cuándo usarlos es fundamental para escribir código C robusto y eficiente. Cada tipo tiene su propósito y usar el tipo correcto te evitará innumerables dolores de cabeza en el futuro.