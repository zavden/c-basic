# Archivos Binarios: fread y fwrite

## ¿Qué es un archivo binario?

Un archivo binario contiene bytes crudos, sin interpretación de texto. Ejemplos: imágenes, audio, datos serializados, shaders compilados.

## fwrite: escribir datos binarios

```c
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *fp);
```

Escribe `count` elementos de `size` bytes desde `ptr` al archivo:

```c
int datos[] = {10, 20, 30, 40, 50};
FILE *fp = fopen("datos.bin", "wb");
if (fp == NULL) return 1;

size_t escritos = fwrite(datos, sizeof(int), 5, fp);
printf("Escritos: %zu elementos\n", escritos);  // 5

fclose(fp);
```

## fread: leer datos binarios

```c
size_t fread(void *ptr, size_t size, size_t count, FILE *fp);
```

Lee `count` elementos de `size` bytes del archivo a `ptr`:

```c
int leidos_datos[5];
FILE *fp = fopen("datos.bin", "rb");
if (fp == NULL) return 1;

size_t leidos = fread(leidos_datos, sizeof(int), 5, fp);
printf("Leidos: %zu elementos\n", leidos);  // 5

fclose(fp);
```

## Escribir/leer structs

```c
typedef struct {
    char nombre[30];
    int edad;
    float promedio;
} Estudiante;

// Escribir un array de structs
Estudiante grupo[] = {
    {"Ana", 22, 9.1f},
    {"Pedro", 25, 8.5f},
};

FILE *fp = fopen("grupo.bin", "wb");
fwrite(grupo, sizeof(Estudiante), 2, fp);
fclose(fp);

// Leer de vuelta
Estudiante grupo_leido[2];
fp = fopen("grupo.bin", "rb");
fread(grupo_leido, sizeof(Estudiante), 2, fp);
fclose(fp);
// grupo_leido[0].nombre == "Ana", etc.
```

## Verificar fread

`fread` retorna cuántos elementos leyó. Si retorna menos de lo esperado, hubo EOF o error:

```c
size_t n = fread(buffer, sizeof(int), 100, fp);
if (n < 100) {
    if (feof(fp)) {
        printf("Fin de archivo: solo habia %zu elementos\n", n);
    } else if (ferror(fp)) {
        perror("Error de lectura");
    }
}
```

## Portabilidad

Los archivos binarios **no son portables** entre:
- Arquitecturas con distinto **endianness** (little-endian vs big-endian).
- Compiladores con distinto **padding** en structs.
- Plataformas con distinto `sizeof(int)`.

Para datos portables, usa formatos estandarizados (JSON, protobuf, etc.).

## Texto vs Binario: cuándo usar cada uno

| Aspecto | Texto | Binario |
|---------|-------|---------|
| Legible por humanos | Sí | No |
| Tamaño | Mayor (caracteres ASCII) | Menor (bytes crudos) |
| Velocidad | Más lento (parsing) | Más rápido (copia directa) |
| Portabilidad | Alta | Baja |
| Ejemplo | `.txt`, `.csv`, `.json`, `.wgsl` | `.bin`, `.png`, `.wav` |

## Conexión con WebGPU

Los shaders WGSL son archivos de texto (se leen con `fgets` o `fread` en modo texto).
Los buffers de vértices y texturas son datos binarios que se cargan con `fread` en modo binario.
