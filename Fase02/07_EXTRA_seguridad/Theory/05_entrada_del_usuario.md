# Entrada del Usuario: Nunca Confíes

## La regla fundamental

> **Toda entrada del usuario es potencialmente maliciosa.**

Esto incluye: teclado, archivos, red, variables de entorno, argumentos de línea de comandos, nombres de archivo, y cualquier dato que no controles directamente.

## Validación de entrada

### Strings: siempre con límite

```c
// MAL
char buf[100];
scanf("%s", buf);              // Sin límite
gets(buf);                     // Eliminada en C11, sin límite

// BIEN
char buf[100];
fgets(buf, sizeof(buf), stdin);           // Respeta el límite
scanf("%99s", buf);                        // Límite explícito (tamaño - 1)
buf[sizeof(buf) - 1] = '\0';             // Asegurar terminador
```

### Números: validar rango

```c
// MAL: atoi no reporta errores
int n = atoi(user_input);     // "abc" → 0, "99999999999" → overflow

// BIEN: strtol con validación completa
char *end;
errno = 0;
long val = strtol(user_input, &end, 10);

if (end == user_input) {
    printf("Error: no es un numero\n");
} else if (*end != '\0' && *end != '\n') {
    printf("Error: caracteres extra: '%s'\n", end);
} else if (errno == ERANGE || val < 0 || val > 1000) {
    printf("Error: fuera de rango [0, 1000]\n");
} else {
    int n = (int)val;  // Seguro usar
}
```

### Índices: verificar límites

```c
int indice = obtener_indice_usuario();

// SIEMPRE verificar antes de usar
if (indice < 0 || indice >= tam_array) {
    printf("Indice fuera de rango\n");
    return;
}
array[indice] = valor;
```

### Tamaños: verificar antes de malloc

```c
int n = obtener_tamano_usuario();

if (n <= 0 || n > MAX_PERMITIDO) {
    printf("Tamano invalido\n");
    return;
}

// Verificar overflow de la multiplicación
if ((size_t)n > SIZE_MAX / sizeof(int)) {
    printf("Tamano demasiado grande\n");
    return;
}

int *arr = malloc((size_t)n * sizeof(int));
if (arr == NULL) {
    printf("Sin memoria\n");
    return;
}
```

## Sanitización vs Validación

- **Validación**: verificar que la entrada cumple criterios y rechazarla si no. Es preferible.
- **Sanitización**: modificar la entrada para hacerla segura (quitar caracteres peligrosos, truncar, etc.). Es más frágil.

```c
// Validación: rechazar si no es alfanumérico
int es_alfanumerico(const char *s) {
    for (const char *p = s; *p; p++) {
        if (!isalnum(*p) && *p != ' ') return 0;
    }
    return 1;
}

if (!es_alfanumerico(input)) {
    printf("Entrada invalida: solo letras y numeros\n");
    return;
}
```

## Principio de mínimo privilegio

No pidas más datos de los necesarios. Si necesitas un número del 1 al 10, verifica exactamente eso. No asumas que el usuario te dará algo razonable.

## Checklist de entrada segura

1. ☐ ¿Verifico el tamaño del buffer antes de copiar?
2. ☐ ¿Uso fgets en vez de gets/scanf("%s")?
3. ☐ ¿Verifico errores de strtol/strtod?
4. ☐ ¿Verifico el rango de los números?
5. ☐ ¿Verifico los índices antes de acceder a arrays?
6. ☐ ¿Verifico que malloc/calloc no devolvieron NULL?
7. ☐ ¿Verifico overflow en multiplicaciones de tamaños?
