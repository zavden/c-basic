# Inspeccionar Variables y Memoria

## print: el comando más usado

```
(gdb) print variable       ← Valor de una variable
(gdb) print *ptr           ← Valor al que apunta un puntero
(gdb) print arr[3]         ← Elemento de un array
(gdb) print persona.nombre ← Campo de un struct
(gdb) print persona->edad  ← Campo via puntero a struct
```

## Formato de impresión

```
(gdb) print x           ← Decimal (default)
(gdb) print/x x         ← Hexadecimal
(gdb) print/o x         ← Octal
(gdb) print/t x         ← Binario
(gdb) print/c x         ← Carácter
(gdb) print/f x         ← Float
(gdb) print/s ptr       ← String (char*)
```

## Imprimir arrays

```
(gdb) print arr          ← Solo muestra el primer elemento (decay a puntero)
(gdb) print *arr@5       ← Imprimir 5 elementos desde arr
(gdb) print arr[0]@10    ← Los primeros 10 elementos
```

## Imprimir structs

```c
typedef struct { char nombre[30]; int edad; float nota; } Estudiante;
```

```
(gdb) print est             ← Muestra todo el struct
$1 = {nombre = "Ana", edad = 22, nota = 9.15}

(gdb) print est.nombre      ← Un campo
(gdb) print est.edad
```

## display: imprimir automáticamente en cada paso

```
(gdb) display i             ← Muestra 'i' después de cada next/step
(gdb) display *ptr
(gdb) undisplay 1           ← Dejar de mostrar display #1
(gdb) info display          ← Ver todos los displays activos
```

Muy útil para seguir una variable que cambia en un bucle.

## watch: breakpoint cuando una variable cambia

```
(gdb) watch x               ← Se detiene cuando 'x' cambia de valor
(gdb) watch arr[5]           ← Cuando arr[5] cambia
(gdb) watch *ptr             ← Cuando lo apuntado por ptr cambia
```

GDB te muestra el valor anterior y el nuevo:
```
Hardware watchpoint 2: x
Old value = 10
New value = 20
```

## Examinar memoria cruda: x

```
(gdb) x/4xw &variable      ← 4 words en hexadecimal
(gdb) x/8xb ptr             ← 8 bytes en hexadecimal
(gdb) x/s str               ← Como string
(gdb) x/10i main            ← 10 instrucciones de ensamblador
```

Formato: `x/NFS dirección`
- **N** = cantidad
- **F** = formato (x=hex, d=decimal, c=char, s=string, i=instrucción)
- **S** = tamaño (b=byte, h=halfword, w=word, g=giant/8bytes)

## Expresiones en print

GDB puede evaluar expresiones C:

```
(gdb) print a + b
(gdb) print sizeof(int)
(gdb) print (float)x / y
(gdb) print strlen(nombre)
```

## ptype: ver el tipo de una variable

```
(gdb) ptype variable       ← Tipo de la variable
(gdb) ptype est             ← Definición completa del struct
type = struct {
    char nombre[30];
    int edad;
    float nota;
}
```

## Comparación con Python

En Python, usas `print()` y `pdb`. En C+GDB:

| Python (pdb) | C (GDB) |
|--------------|---------|
| `p variable` | `print variable` |
| `pp objeto` | `print *struct_ptr` |
| `locals()` | `info locals` |
| `type(x)` | `ptype x` |
