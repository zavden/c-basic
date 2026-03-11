# fopen y fclose: Abrir y Cerrar Archivos

## Concepto

En C, un archivo abierto se representa con un puntero `FILE *`. Las funciones `fopen` abre el archivo y `fclose` lo cierra.

```c
#include <stdio.h>

FILE *fp = fopen("datos.txt", "r");  // Abrir para lectura
if (fp == NULL) {
    perror("Error al abrir");
    return 1;
}
// ... usar el archivo ...
fclose(fp);  // SIEMPRE cerrar
```

## Modos de apertura

| Modo | Significado | Si no existe | Si existe |
|------|-------------|-------------|-----------|
| `"r"` | Lectura texto | Error (NULL) | Lee desde el inicio |
| `"w"` | Escritura texto | Crea nuevo | **Trunca** (borra contenido) |
| `"a"` | Append texto | Crea nuevo | Escribe al final |
| `"r+"` | Lectura+escritura | Error (NULL) | Lee/escribe |
| `"w+"` | Lectura+escritura | Crea nuevo | **Trunca** |
| `"a+"` | Lectura+append | Crea nuevo | Lee desde inicio, escribe al final |
| `"rb"` | Lectura binario | Error (NULL) | Lee bytes crudos |
| `"wb"` | Escritura binario | Crea nuevo | **Trunca**, escribe bytes |

## Texto vs Binario

- **Texto** (`"r"`, `"w"`, `"a"`): el sistema puede traducir `\n` ↔ `\r\n` (en Windows). En Linux no hay diferencia.
- **Binario** (`"rb"`, `"wb"`): lee/escribe bytes tal cual, sin traducción. Usar para imágenes, datos serializados, shaders compilados.

## SIEMPRE verificar fopen

`fopen` retorna `NULL` si falla (archivo no encontrado, sin permisos, disco lleno):

```c
FILE *fp = fopen("config.txt", "r");
if (fp == NULL) {
    perror("fopen config.txt");  // Imprime: "fopen config.txt: No such file or directory"
    return 1;
}
```

`perror()` imprime el mensaje de error del sistema. Es más informativo que un `printf` genérico.

## SIEMPRE cerrar con fclose

```c
fclose(fp);
fp = NULL;  // Buena práctica: evitar usar después de cerrar
```

¿Qué pasa si no cierras?
- Los datos pendientes en el buffer podrían **no escribirse** al disco.
- El sistema operativo tiene un límite de archivos abiertos por proceso (~1024 en Linux).
- En programas largos, puedes quedarte sin descriptores de archivo.

## Patrón seguro

```c
FILE *fp = fopen(ruta, modo);
if (fp == NULL) {
    perror("fopen");
    return -1;  // o goto cleanup
}

// ... operaciones con fp ...

fclose(fp);
fp = NULL;
```

## Conexión con WebGPU

Para cargar shaders WGSL desde disco, usarás exactamente este patrón:

```c
FILE *fp = fopen("shader.wgsl", "r");
if (fp == NULL) { /* error */ }
// leer todo el contenido a un buffer
fclose(fp);
// pasar el buffer a wgpuShaderModuleCreateWGSL(...)
```
