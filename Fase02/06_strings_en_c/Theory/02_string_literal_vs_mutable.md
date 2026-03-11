# String Literal vs String Mutable

## Dos formas de crear strings, dos comportamientos distintos

Esta es una de las trampas más sutiles de C. Hay dos formas de crear un string que **parecen** iguales pero son radicalmente distintas:

```c
char arr[] = "Hola";    // Array local: MUTABLE (puedes cambiar caracteres)
char *ptr  = "Hola";    // Puntero a literal: INMUTABLE (no lo toques)
```

## Forma 1: `char arr[] = "Hola"` (array mutable)

El compilador **copia** el literal `"Hola"` en un array local en el stack. Tienes tu propia copia y puedes modificarla:

```c
char arr[] = "Hola";
arr[0] = 'M';          // OK: arr ahora es "Mola"
printf("%s\n", arr);   // "Mola"
```

En memoria:

```
Stack (tu copia privada):
  arr → ['H']['o']['l']['a']['\0']  ← puedes escribir aquí
```

## Forma 2: `char *ptr = "Hola"` (puntero a literal)

El compilador almacena `"Hola"` en una sección de **memoria de solo lectura** (read-only data segment). `ptr` es solo un puntero a esa zona:

```c
char *ptr = "Hola";
ptr[0] = 'M';          // CRASH: Segmentation fault (o comportamiento indefinido)
```

En memoria:

```
Read-only data (compartido, no modificable):
  "Hola\0" vive aquí

Stack:
  ptr → apunta a la zona read-only
```

## ¿Por qué existe esta diferencia?

Los literales de string (`"Hola"`) pueden ser **compartidos** por el compilador. Si escribes `"Hola"` en 10 sitios del código, el compilador puede usar la misma dirección para todos. Si permitiera modificarlos, un cambio en uno afectaría a los demás. Por eso los pone en memoria de solo lectura.

## Buena práctica: `const char *`

Si usas un puntero a literal, decláralo como `const` para que el compilador te avise si intentas modificarlo:

```c
const char *ptr = "Hola";
// ptr[0] = 'M';  // ERROR DE COMPILACIÓN (no runtime crash)
```

Sin `const`, el crash ocurre en **ejecución** (Segmentation fault). Con `const`, el error se detecta en **compilación** (mucho mejor).

## Tabla resumen

| Aspecto | `char arr[] = "X"` | `char *ptr = "X"` |
|---------|--------------------|--------------------|
| Memoria | Stack (copia privada) | Read-only data (compartida) |
| Modificable | **Sí** | **No** (crash o UB) |
| sizeof | Tamaño del array (incluye `\0`) | Tamaño del puntero (8) |
| Reasignable | No (`arr = otra` es error) | Sí (`ptr = otra` es válido) |
| Uso típico | Buffer de trabajo | Texto constante |

## Caso práctico

```c
// CORRECTO: texto que vas a modificar → usa char[]
char buffer[100] = "Mensaje inicial";
buffer[0] = 'm';  // OK

// CORRECTO: texto que solo vas a leer → usa const char*
const char *error = "Error: archivo no encontrado";
printf("%s\n", error);  // OK, solo lectura

// INCORRECTO: puntero a literal sin const
char *peligro = "No me modifiques";
// peligro[0] = 'S';  // Crash en Linux, UB en general
```
