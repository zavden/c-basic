# `NULL`, Punteros Nulos y Segmentation Faults

## ¿Qué es `NULL`?

`NULL` es una constante especial que representa "este puntero no apunta a nada válido". Se define en `<stdio.h>`, `<stdlib.h>` y `<stddef.h>`. Internamente, `NULL` es el valor `0` convertido a puntero.

```c
int *ptr = NULL;  // ptr no apunta a ninguna dirección válida
```

En Python, el equivalente sería `None`:
```python
# Python:
ref = None
if ref is not None:
    print(ref)
```

```c
// C:
int *ptr = NULL;
if (ptr != NULL) {
    printf("%d\n", *ptr);
}
```

## ¿Por qué usar `NULL`?

Sirve para:
1. **Inicializar** punteros que todavía no tienen un destino.
2. **Señalizar** que una función no encontró resultado (ej. `malloc` devuelve `NULL` si falla).
3. **Protegerse** contra errores verificando antes de desreferenciar.

```c
int *ptr = NULL;  // Bueno: inicializado a NULL
int *ptr2;        // PELIGROSO: contiene BASURA (una dirección aleatoria)
```

## El Segmentation Fault (segfault)

Si intentas desreferenciar un puntero `NULL` o un puntero inválido, el sistema operativo **mata tu programa** con un error llamado *segmentation fault* (violación de segmento):

```c
int *ptr = NULL;
*ptr = 42;  // CRASH: Segmentation fault (signal 11)
```

El sistema operativo protege la dirección `0x0` (y regiones cercanas) específicamente para detectar estos errores. Si intentas leer o escribir ahí, Linux intercepta el acceso y termina el proceso.

En Python, el equivalente sería un `AttributeError: 'NoneType' has no attribute...`, pero en Python el programa lanza una excepción que puedes atrapar. En C, el segfault **mata el programa sin remedio** (a menos que manejes señales, algo avanzado).

## Punteros sin inicializar (peor que NULL)

Un puntero sin inicializar contiene **basura**: la dirección que había en esa celda de RAM de una ejecución anterior. Esto es **peor** que `NULL` porque:

- `NULL` siempre causa segfault (predecible, fácil de detectar).
- Un puntero basura **puede** apuntar a una dirección válida por casualidad, corrompiendo datos silenciosamente.

```c
int *ptr;       // Sin inicializar: contiene una dirección ALEATORIA
*ptr = 42;      // Podría: crashear, corromper datos, o "funcionar" por suerte
                // Los tres resultados son posibles. NUNCA hagas esto.
```

**Regla de oro:** Siempre inicializa tus punteros. Si no tienes una dirección válida todavía, usa `NULL`:

```c
int *ptr = NULL;  // Seguro: si olvidas asignarlo, al menos crashea de forma predecible
```

## Patrón de verificación

Antes de desreferenciar un puntero recibido como parámetro, siempre comprueba que no sea `NULL`:

```c
void procesar(int *dato) {
    if (dato == NULL) {
        printf("Error: puntero nulo\n");
        return;  // Salir sin hacer nada
    }
    // Seguro: dato apunta a algo válido
    *dato = *dato * 2;
}
```

Este patrón lo verás en **toda** API profesional de C, incluyendo WebGPU donde las funciones reciben punteros a descriptors y deben verificarlos.

## Resumen: jerarquía de peligro

| Estado del puntero | Peligro | Resultado al desreferenciar |
|--------------------|---------|----------------------------|
| Apunta a variable válida | Seguro ✅ | Funciona correctamente |
| `NULL` | Predecible 🟡 | Segfault inmediato (fácil de depurar) |
| Sin inicializar (basura) | **Impredecible** 🔴 | Puede crashear, corromper, o "funcionar" |
| Variable ya liberada | **Silencioso** 🔴 | Puede funcionar hoy y crashear mañana |
