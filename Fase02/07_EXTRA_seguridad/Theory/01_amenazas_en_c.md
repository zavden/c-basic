# Amenazas de Seguridad en C

## ¿Por qué C es especialmente vulnerable?

C te da control total sobre la memoria. Eso es su mayor fortaleza y su mayor debilidad. A diferencia de Python, Java o Rust, C **no verifica**:

- Límites de arrays (no hay `IndexError`)
- Validez de punteros (no hay garbage collector)
- Tipos en tiempo de ejecución (no hay `TypeError`)
- Desbordamiento de enteros (no hay `OverflowError`)

El resultado: la inmensa mayoría de vulnerabilidades históricas en sistemas operativos, navegadores y servidores están causadas por errores en código C/C++.

## Las 5 grandes amenazas

### 1. Buffer Overflow (desbordamiento de buffer)
Escribir más datos de los que caben en un array. Es el exploit más clásico de la historia.

```c
char buffer[8];
strcpy(buffer, "AAAAAAAAAAAAAAAAAAAAA");  // Sobrescribe el stack
```

### 2. Format String Attack (ataque de cadena de formato)
Pasar entrada del usuario directamente como formato a `printf`.

```c
char *input = get_user_input();
printf(input);  // Si input = "%x %x %x" → lee el stack
```

### 3. Integer Overflow (desbordamiento de enteros)
Los enteros en C tienen un rango fijo. Desbordarlos puede causar cálculos erróneos que llevan a buffer overflows.

```c
int n = 1000000;
int size = n * sizeof(int);  // Puede desbordar si n es muy grande
char *buf = malloc(size);     // Reserva menos de lo necesario
```

### 4. Use-After-Free / Double Free
Usar memoria después de liberarla o liberar dos veces. Permite a un atacante controlar qué datos se escriben en la memoria reciclada.

### 5. Null Pointer Dereference
Desreferenciar un puntero NULL causa crash (DoS). En algunos sistemas antiguos, podía explotarse para ejecución de código.

## Impacto real

- **CVE-2014-0160 (Heartbleed)**: Buffer over-read en OpenSSL. Permitía leer memoria del servidor incluyendo claves privadas.
- **CVE-2017-13089 (Wget)**: Buffer overflow en el stack. Ejecución remota de código.
- **Morris Worm (1988)**: El primer gusano de Internet. Explotaba un buffer overflow en `gets()` del finger daemon.

## Mentalidad defensiva

> "En C, todo lo que no verificas explícitamente es una vulnerabilidad potencial."

Cada entrada del usuario, cada tamaño de buffer, cada puntero, cada resultado de función debe ser verificado. La seguridad en C no es un añadido: es parte fundamental del código correcto.
