# Lectura de Archivos de Texto

## Funciones principales

### fgets: leer línea por línea

La función más segura para leer texto. Lee hasta `n-1` caracteres o hasta `\n`:

```c
char linea[256];
while (fgets(linea, sizeof(linea), fp) != NULL) {
    // linea contiene la línea leída (incluyendo \n)
    printf("%s", linea);
}
```

- Retorna `NULL` al llegar al final del archivo (EOF) o si hay error.
- **Incluye** el `\n` al final de la línea (si cabe).
- Siempre pone `\0` al final.
- Segura: nunca escribe más de `n` bytes.

### Quitar el `\n` de fgets

```c
linea[strcspn(linea, "\n")] = '\0';
```

### fscanf: leer con formato

Similar a `scanf`, pero desde un archivo:

```c
int edad;
float nota;
char nombre[50];
fscanf(fp, "%s %d %f", nombre, &edad, &nota);
```

Limitaciones:
- `%s` lee solo hasta el primer espacio.
- Difícil manejar líneas con formatos irregulares.
- No tan seguro como `fgets` + `sscanf`.

### fgetc: leer carácter por carácter

```c
int c;  // int, no char (para poder comparar con EOF)
while ((c = fgetc(fp)) != EOF) {
    putchar(c);
}
```

`EOF` es una constante especial (normalmente -1). Por eso `fgetc` retorna `int`, no `char`.

## Patrón recomendado: fgets + sscanf

Combina la seguridad de `fgets` con el parsing de `sscanf`:

```c
char linea[256];
while (fgets(linea, sizeof(linea), fp) != NULL) {
    int id;
    float valor;
    if (sscanf(linea, "%d %f", &id, &valor) == 2) {
        printf("ID=%d, Valor=%.2f\n", id, valor);
    } else {
        fprintf(stderr, "Linea mal formada: %s", linea);
    }
}
```

Ventajas:
- `fgets` controla el tamaño del buffer.
- `sscanf` parsea desde el string ya leído (sin riesgo de overflow).
- Puedes verificar cuántos campos se leyeron correctamente.

## Detectar fin de archivo

```c
// Opción 1: fgets retorna NULL
while (fgets(linea, sizeof(linea), fp) != NULL) { ... }

// Opción 2: feof (SOLO después de una lectura fallida)
if (feof(fp)) {
    // Llegamos al final del archivo
}

// INCORRECTO: while(!feof(fp)) — lee una línea de más
// feof solo es true DESPUÉS de intentar leer más allá del final
```

## Comparación con Python

```python
# Python
with open("datos.txt", "r") as f:
    for linea in f:
        print(linea, end="")
```

```c
// C
FILE *fp = fopen("datos.txt", "r");
if (fp == NULL) { perror("fopen"); return 1; }
char linea[256];
while (fgets(linea, sizeof(linea), fp) != NULL) {
    printf("%s", linea);
}
fclose(fp);
```

La diferencia principal: en Python el `with` cierra automáticamente. En C, tú eres responsable del `fclose`.
