# Backtrace y Diagnóstico de Segfaults

## ¿Qué es un segmentation fault?

Un **segfault** ocurre cuando tu programa intenta acceder a memoria que no le pertenece:
- Desreferenciar un puntero NULL.
- Acceder más allá del final de un array.
- Usar un puntero después de `free()`.
- Escribir en memoria de solo lectura.

En Python obtienes un traceback legible. En C obtienes: `Segmentation fault (core dumped)`. Sin GDB, no sabes **dónde** ni **por qué**.

## backtrace: la herramienta clave

```
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
0x0000555555555169 in procesar (ptr=0x0) at programa.c:8

(gdb) backtrace
#0  procesar (ptr=0x0) at programa.c:8       ← AQUÍ crasheó
#1  main () at programa.c:15                  ← Llamado desde aquí
```

El backtrace muestra la **pila de llamadas**: quién llamó a quién, con qué argumentos, en qué línea.

## Leer un backtrace

```
(gdb) bt
#0  vec3_normalizar (v=0x0) at vector.c:25      ← Frame 0: donde crasheó
#1  particula_actualizar (p=0x...) at particula.c:42   ← Frame 1: quien llamó
#2  mundo_step (m=0x..., dt=0.016) at mundo.c:88       ← Frame 2: más arriba
#3  main () at main.c:30                                ← Frame 3: main
```

- **Frame #0**: donde ocurrió el crash. `ptr=0x0` → ¡puntero NULL!
- Los frames superiores muestran cómo llegaste ahí.

## Navegar por los frames

```
(gdb) frame 0              ← Ir al frame del crash
(gdb) frame 1              ← Ir al frame del llamante
(gdb) up                   ← Subir un frame
(gdb) down                 ← Bajar un frame

(gdb) info locals          ← Variables locales del frame actual
(gdb) info args            ← Argumentos del frame actual
(gdb) list                 ← Código fuente del frame actual
```

## Ejemplo: diagnosticar un segfault

```c
void procesar(int *datos, int n) {
    for (int i = 0; i <= n; i++) {  // Bug: <= en vez de <
        datos[i] *= 2;               // Línea 8: crash aquí cuando i == n
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    procesar(arr, 5);               // n=5, pero arr tiene índices 0-4
    return 0;
}
```

Sesión GDB:
```
$ gdb ./programa
(gdb) run
Program received signal SIGSEGV...

(gdb) bt
#0  procesar (datos=0x7fff..., n=5) at prog.c:8
#1  main () at prog.c:13

(gdb) print i
$1 = 5          ← i == n, pero el último índice válido es n-1

(gdb) print datos[5]
Cannot access memory at address...   ← Fuera de límites
```

Diagnóstico: `<=` debería ser `<` en la condición del for.

## Segfaults comunes y su diagnóstico en GDB

### 1. Puntero NULL
```
(gdb) bt
#0  func (ptr=0x0) at file.c:10    ← ptr=0x0 = NULL
```
Solución: verificar NULL antes de usar.

### 2. Acceso fuera de límites
```
(gdb) print i
$1 = 100    ← Pero el array solo tiene 50 elementos
```
Solución: verificar índices.

### 3. Use after free
```
(gdb) print *ptr
Cannot access memory...   ← La memoria ya fue liberada
```
Solución: no usar punteros después de `free()`.

### 4. Stack overflow (recursión infinita)
```
(gdb) bt
#0    factorial(n=0) at prog.c:3
#1    factorial(n=0) at prog.c:3
#2    factorial(n=0) at prog.c:3
... (miles de frames iguales)
```
Solución: agregar caso base correcto.

## Core dumps

Si el programa crashea fuera de GDB, puedes analizar el core dump:

```bash
# Habilitar core dumps
ulimit -c unlimited

# Ejecutar (crashea y genera core)
./programa
# Segmentation fault (core dumped)

# Analizar con GDB
gdb ./programa core
(gdb) bt         ← Ver dónde crasheó
```
