# Escritura de Archivos de Texto

## Funciones principales

### fprintf: escritura formateada

Igual que `printf`, pero escribe a un archivo:

```c
FILE *fp = fopen("salida.txt", "w");
if (fp == NULL) { perror("fopen"); return 1; }

fprintf(fp, "Nombre: %s\n", "Ana");
fprintf(fp, "Edad: %d\n", 25);
fprintf(fp, "Promedio: %.2f\n", 9.15);

fclose(fp);
```

### fputs: escribir un string

```c
fputs("Hola mundo\n", fp);  // No añade \n automáticamente
```

### fputc: escribir un carácter

```c
fputc('A', fp);
fputc('\n', fp);
```

## Modos de escritura

### `"w"` — Truncar y escribir

**PELIGRO**: si el archivo existe, borra todo su contenido:

```c
FILE *fp = fopen("datos.txt", "w");
// Si datos.txt tenía contenido, ahora está vacío
fprintf(fp, "Nuevo contenido\n");
fclose(fp);
```

### `"a"` — Append (añadir al final)

Seguro: no borra el contenido existente:

```c
FILE *fp = fopen("log.txt", "a");
fprintf(fp, "[%s] Evento: %s\n", timestamp, mensaje);
fclose(fp);
```

## Buffering

C usa buffers internos para la escritura. Los datos no se escriben al disco inmediatamente:

```c
fprintf(fp, "datos...");  // Puede estar solo en el buffer
fflush(fp);               // FUERZA escritura al disco
// O fclose(fp) también hace flush automáticamente
```

Tres tipos de buffering:
- **Full buffered**: escribe cuando el buffer se llena (~4KB). Es el default para archivos.
- **Line buffered**: escribe cuando encuentra `\n`. Default para `stdout` (terminal).
- **Unbuffered**: escribe inmediatamente. `stderr` es unbuffered.

## stdout y stderr como archivos

`stdout` y `stderr` son `FILE *` globales:

```c
fprintf(stdout, "Mensaje normal\n");     // Igual que printf
fprintf(stderr, "Error: algo falló\n");  // Va a stderr

// En la terminal puedes redirigirlos por separado:
// ./programa > salida.txt 2> errores.txt
```

## Verificar escritura

`fprintf` retorna el número de caracteres escritos, o un valor negativo si falla:

```c
int escritos = fprintf(fp, "datos importantes\n");
if (escritos < 0) {
    perror("Error al escribir");
}
```

También puedes verificar con `ferror`:

```c
fprintf(fp, "datos...\n");
if (ferror(fp)) {
    perror("Error de escritura");
}
```

## Patrón: log a archivo

```c
void log_mensaje(const char *archivo, const char *nivel, const char *msg) {
    FILE *fp = fopen(archivo, "a");  // Append
    if (fp == NULL) {
        perror("log");
        return;
    }
    fprintf(fp, "[%s] %s\n", nivel, msg);
    fclose(fp);
}
```
