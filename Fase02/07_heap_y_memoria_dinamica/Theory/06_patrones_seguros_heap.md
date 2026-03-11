# Patrones Seguros para Gestión del Heap

## El patrón IACL (Init, Allocate, Check, Liberate)

Todo uso del heap debería seguir estos 4 pasos:

```c
// 1. INIT: Declarar el puntero a NULL
int *datos = NULL;

// 2. ALLOCATE: Reservar memoria
datos = malloc(n * sizeof(int));

// 3. CHECK: Verificar que no falló
if (datos == NULL) {
    fprintf(stderr, "Error: sin memoria\n");
    return 1;
}

// ... USAR datos ...

// 4. LIBERATE: Liberar y anular
free(datos);
datos = NULL;
```

## Patrón: función que reserva y devuelve

```c
// La función documenta que el LLAMANTE debe liberar
int *crear_secuencia(int n) {
    int *seq = malloc(n * sizeof(int));
    if (seq == NULL) return NULL;  // Propagar el error

    for (int i = 0; i < n; i++) {
        seq[i] = i + 1;
    }
    return seq;  // Caller owns this memory
}

int main() {
    int *datos = crear_secuencia(10);
    if (datos == NULL) {
        fprintf(stderr, "Error al crear secuencia\n");
        return 1;
    }

    // ... usar datos ...

    free(datos);
    datos = NULL;
    return 0;
}
```

## Patrón: cleanup con goto (limpieza centralizada)

Cuando una función reserva múltiples recursos, usar `goto` para limpiar todo en un solo punto es un patrón **estándar y aceptado** en C (el kernel de Linux lo usa extensivamente):

```c
int procesar_datos(const char *ruta) {
    int resultado = -1;  // Error por defecto
    int *buffer = NULL;
    int *indices = NULL;
    FILE *archivo = NULL;

    buffer = malloc(1000 * sizeof(int));
    if (buffer == NULL) goto cleanup;

    indices = malloc(100 * sizeof(int));
    if (indices == NULL) goto cleanup;

    archivo = fopen(ruta, "r");
    if (archivo == NULL) goto cleanup;

    // ... procesar ...
    resultado = 0;  // Éxito

cleanup:
    free(buffer);     // free(NULL) es seguro
    free(indices);    // free(NULL) es seguro
    if (archivo) fclose(archivo);
    return resultado;
}
```

## Patrón: wrapper de malloc seguro

```c
void *malloc_seguro(size_t bytes) {
    void *ptr = malloc(bytes);
    if (ptr == NULL) {
        fprintf(stderr, "FATAL: sin memoria (%zu bytes)\n", bytes);
        exit(1);
    }
    return ptr;
}

// Uso: nunca necesitas verificar NULL después
int *datos = malloc_seguro(100 * sizeof(int));
```

## Patrón: free seguro con macro

```c
#define FREE_SAFE(ptr) do { free(ptr); (ptr) = NULL; } while(0)

int *p = malloc(100);
// ... usar ...
FREE_SAFE(p);  // Libera y pone a NULL en una sola línea
```

## Checklist antes de entregar código

1. ☐ ¿Cada `malloc`/`calloc` tiene su correspondiente `free`?
2. ☐ ¿Verifico `NULL` después de cada reserva?
3. ☐ ¿Pongo el puntero a `NULL` después de `free`?
4. ☐ ¿Uso una variable temporal con `realloc`?
5. ☐ ¿Los accesos a arrays dinámicos están dentro de los límites?
6. ☐ ¿No devuelvo direcciones de variables locales?
7. ☐ ¿Está claro quién es responsable de liberar cada bloque?
8. ☐ ¿He ejecutado Valgrind o AddressSanitizer?

## Conexión con WebGPU

Los buffers de WebGPU (`wgpuBufferCreate`, `wgpuBufferRelease`) siguen exactamente el mismo patrón: crear → verificar → usar → liberar. La API de WebGPU implementa reference counting internamente, pero la responsabilidad de llamar `Release` es tuya. Los mismos errores aplican: olvidar release (leak), usar después de release (use-after-free), doble release.
