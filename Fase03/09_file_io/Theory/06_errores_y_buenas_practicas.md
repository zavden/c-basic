# Errores Comunes y Buenas Prácticas en File I/O

## Errores comunes

### 1. No verificar fopen

```c
// MAL
FILE *fp = fopen("datos.txt", "r");
fgets(linea, sizeof(linea), fp);  // CRASH si fp es NULL

// BIEN
FILE *fp = fopen("datos.txt", "r");
if (fp == NULL) { perror("fopen"); return 1; }
```

### 2. No cerrar el archivo

```c
// MAL: leak de file descriptor
void procesar(const char *ruta) {
    FILE *fp = fopen(ruta, "r");
    if (fp == NULL) return;
    // ... procesar ...
    return;  // ¡Olvidaste fclose!
}
```

### 3. Usar while(!feof(fp))

```c
// MAL: lee una iteración de más
while (!feof(fp)) {
    fgets(linea, sizeof(linea), fp);
    procesar(linea);  // Procesa basura en la última iteración
}

// BIEN: verificar el retorno de fgets
while (fgets(linea, sizeof(linea), fp) != NULL) {
    procesar(linea);
}
```

### 4. Modo "w" destruye el contenido

```c
// PELIGRO: si datos.txt existía, su contenido se borró
FILE *fp = fopen("datos.txt", "w");
// Usa "a" para append, o "r+" para leer/escribir sin truncar
```

### 5. fgets incluye el \n

```c
fgets(linea, sizeof(linea), fp);
// linea = "texto\n\0"  (¡incluye el salto de línea!)

// Siempre quitar:
linea[strcspn(linea, "\n")] = '\0';
```

### 6. Buffer insuficiente para fgets

```c
char linea[10];
fgets(linea, sizeof(linea), fp);
// Si la línea tiene más de 9 chars, se trunca.
// fgets lee el resto en la SIGUIENTE llamada.
// Solución: usar un buffer suficientemente grande (256, 1024).
```

## Buenas prácticas

### 1. Patrón open-use-close con goto

```c
int procesar_archivo(const char *ruta) {
    int resultado = -1;
    FILE *fp = fopen(ruta, "r");
    if (fp == NULL) {
        perror("fopen");
        goto fin;
    }

    char linea[256];
    while (fgets(linea, sizeof(linea), fp) != NULL) {
        // procesar...
    }

    resultado = 0;

fin:
    if (fp != NULL) fclose(fp);
    return resultado;
}
```

### 2. Función helper para leer archivo completo

Encapsular el patrón fseek+ftell+malloc+fread en una función reutilizable (ver Theory 05).

### 3. Usar perror para mensajes claros

```c
if (fp == NULL) {
    perror("fopen datos.txt");
    // Imprime: "fopen datos.txt: No such file or directory"
    // Mucho más útil que: printf("Error\n");
}
```

### 4. Cerrar en el orden correcto

Si tienes múltiples archivos abiertos, cierra en orden inverso al de apertura. O usa el patrón goto cleanup:

```c
FILE *entrada = fopen("in.txt", "r");
FILE *salida = fopen("out.txt", "w");

// ... usar ambos ...

fclose(salida);
fclose(entrada);
```

### 5. Rutas relativas vs absolutas

```c
// Relativa: relativa al directorio desde donde se ejecuta el programa
fopen("datos/config.txt", "r");

// Absoluta: ruta completa
fopen("/home/debora/proyecto/datos/config.txt", "r");
```

En proyectos reales, las rutas relativas son más portables. Pero cuidado: dependen de dónde ejecutes el programa (`./build/programa` vs `cd build && ./programa`).

## Checklist de File I/O

- [ ] ¿Verificaste que `fopen` no retorne NULL?
- [ ] ¿Llamaste `fclose` en todos los caminos de ejecución (incluido errores)?
- [ ] ¿Usaste `fgets` o `fread` con límite de tamaño?
- [ ] ¿Verificaste el valor de retorno de `fread`/`fwrite`?
- [ ] ¿Quitaste el `\n` de `fgets` si era necesario?
- [ ] ¿Usaste el modo correcto (`"r"` vs `"w"` vs `"a"` vs `"rb"`)?
