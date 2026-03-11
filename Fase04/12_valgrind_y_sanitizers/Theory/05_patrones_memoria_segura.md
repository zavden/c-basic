# Patrones de Memoria Segura en C

## Principio fundamental

Cada `malloc` debe tener exactamente un `free`. No más, no menos.

```
malloc ←──── 1:1 ────→ free
```

## Patrón 1: Asignar NULL después de free

```c
int *p = malloc(100 * sizeof(int));
// ... usar p ...
free(p);
p = NULL;  // Seguro: free(NULL) es no-op, y *p = crash inmediato (detectable)
```

Sin `p = NULL`, el puntero contiene una dirección inválida (dangling pointer) y usarlo es undefined behavior que puede parecer "funcionar".

## Patrón 2: Verificar malloc siempre

```c
int *datos = malloc(n * sizeof(int));
if (datos == NULL) {
    fprintf(stderr, "Error: sin memoria\n");
    return -1;  // o exit(1)
}
```

En sistemas embebidos o con recursos limitados, `malloc` puede fallar. Nunca asumir que retorna no-NULL.

## Patrón 3: Ownership claro

Definir claramente quién es "dueño" de cada bloque de memoria (quién debe hacer `free`):

```c
// La función CREA y retorna: el LLAMANTE es responsable de free
char *crear_mensaje(const char *nombre) {
    char *msg = malloc(100);
    if (msg == NULL) return NULL;
    snprintf(msg, 100, "Hola, %s!", nombre);
    return msg;  // Ownership transferida al llamante
}

// Uso:
char *msg = crear_mensaje("Ana");
// ... usar msg ...
free(msg);  // El llamante libera
```

Documentar el ownership en los comentarios:

```c
// Retorna un buffer nuevo. El llamante debe liberar con free().
char *leer_archivo(const char *ruta);
```

## Patrón 4: Init / Destroy pareados

Para structs con recursos:

```c
typedef struct {
    int *datos;
    int cantidad;
    int capacidad;
} Lista;

int lista_init(Lista *l, int capacidad) {
    l->datos = malloc((size_t)capacidad * sizeof(int));
    if (l->datos == NULL) return -1;
    l->cantidad = 0;
    l->capacidad = capacidad;
    return 0;
}

void lista_destroy(Lista *l) {
    free(l->datos);
    l->datos = NULL;
    l->cantidad = 0;
    l->capacidad = 0;
}
```

Uso:
```c
Lista lista;
lista_init(&lista, 100);
// ... usar ...
lista_destroy(&lista);  // Siempre parear init/destroy
```

## Patrón 5: Cleanup con goto

En funciones con múltiples recursos, usar `goto cleanup` para no olvidar liberaciones:

```c
int procesar() {
    int resultado = -1;
    char *buffer = malloc(1024);
    if (buffer == NULL) goto cleanup;

    FILE *archivo = fopen("datos.txt", "r");
    if (archivo == NULL) goto cleanup;

    // ... procesar ...
    resultado = 0;

cleanup:
    if (archivo) fclose(archivo);
    free(buffer);  // free(NULL) es seguro
    return resultado;
}
```

## Patrón 6: Arrays dinámicos con tamaño

Siempre pasar el tamaño junto al array:

```c
void procesar(int *datos, int n) {  // ← siempre pasar n
    for (int i = 0; i < n; i++) {
        datos[i] *= 2;
    }
}
```

Nunca confiar en "saber" el tamaño desde fuera.

## Checklist de memoria segura

- [ ] Cada `malloc` tiene su `free`
- [ ] Verifico `NULL` después de `malloc`
- [ ] Asigno `NULL` después de `free`
- [ ] El ownership de cada bloque está claro
- [ ] Paso tamaño junto a cada array/buffer
- [ ] Funciones init/destroy están pareadas
- [ ] Uso `goto cleanup` para funciones con múltiples recursos
- [ ] Compilo con `-fsanitize=address,undefined` en desarrollo
- [ ] Ejecuto con Valgrind antes de cada release
