# Leer un Archivo Completo a Memoria

## El patrón: fseek + ftell + malloc + fread

Este es uno de los patrones más importantes en C. Lo usarás para cargar shaders, configuraciones, y cualquier archivo que necesites tener completo en memoria.

```c
char *leer_archivo(const char *ruta, long *tamano_out) {
    FILE *fp = fopen(ruta, "rb");
    if (fp == NULL) return NULL;

    // 1. Ir al final del archivo
    fseek(fp, 0, SEEK_END);

    // 2. Obtener la posición actual (= tamaño del archivo)
    long tamano = ftell(fp);
    if (tamano < 0) { fclose(fp); return NULL; }

    // 3. Volver al inicio
    fseek(fp, 0, SEEK_SET);  // equivale a rewind(fp)

    // 4. Reservar memoria (+1 para \0 si es texto)
    char *buffer = malloc(tamano + 1);
    if (buffer == NULL) { fclose(fp); return NULL; }

    // 5. Leer todo de una vez
    size_t leido = fread(buffer, 1, tamano, fp);
    if ((long)leido != tamano) {
        free(buffer);
        fclose(fp);
        return NULL;
    }

    // 6. Terminar el string (si es texto)
    buffer[tamano] = '\0';

    fclose(fp);
    if (tamano_out != NULL) *tamano_out = tamano;
    return buffer;  // El llamante hace free
}
```

## Paso a paso

1. **`fseek(fp, 0, SEEK_END)`**: mueve el cursor al final del archivo.
2. **`ftell(fp)`**: retorna la posición actual (bytes desde el inicio = tamaño).
3. **`fseek(fp, 0, SEEK_SET)`**: vuelve al inicio para poder leer.
4. **`malloc(tamano + 1)`**: reserva memoria para todo el contenido (+1 para `\0`).
5. **`fread(buffer, 1, tamano, fp)`**: lee `tamano` bytes de una vez.
6. **`buffer[tamano] = '\0'`**: si es texto, lo terminamos como string.

## fseek y SEEK

```c
fseek(fp, offset, origen);
```

| Origen | Constante | Significado |
|--------|-----------|-------------|
| Inicio | `SEEK_SET` | Posición absoluta desde el inicio |
| Actual | `SEEK_CUR` | Relativo a la posición actual |
| Final | `SEEK_END` | Relativo al final del archivo |

```c
fseek(fp, 0, SEEK_SET);   // Ir al inicio
fseek(fp, 0, SEEK_END);   // Ir al final
fseek(fp, 10, SEEK_SET);  // Ir al byte 10
fseek(fp, -5, SEEK_CUR);  // Retroceder 5 bytes
```

## Uso típico: cargar shader

```c
int main() {
    long tamano;
    char *shader = leer_archivo("shader.wgsl", &tamano);
    if (shader == NULL) {
        fprintf(stderr, "No se pudo cargar el shader\n");
        return 1;
    }

    printf("Shader (%ld bytes):\n%s\n", tamano, shader);

    // Pasarlo a WebGPU:
    // WGPUShaderModuleWGSLDescriptor wgslDesc = {
    //     .code = shader,
    // };

    free(shader);
    return 0;
}
```

## Comparación con Python

```python
# Python: una línea
contenido = open("archivo.txt").read()

# Python explícito:
with open("archivo.txt", "r") as f:
    contenido = f.read()
```

En C no hay `.read()` que lo haga todo. El patrón de fseek+ftell+malloc+fread es el equivalente manual.
