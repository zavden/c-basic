# Comandos Básicos de GDB

## Iniciar GDB

```bash
gdb ./programa              # Cargar programa
gdb --args ./programa arg1  # Con argumentos de línea de comandos
```

Dentro de GDB, verás el prompt `(gdb)`.

## Comandos esenciales

| Comando | Abreviación | Acción |
|---------|-------------|--------|
| `run` | `r` | Ejecutar el programa |
| `run arg1 arg2` | `r arg1 arg2` | Ejecutar con argumentos |
| `break main` | `b main` | Breakpoint en función `main` |
| `break 42` | `b 42` | Breakpoint en línea 42 |
| `break archivo.c:42` | `b archivo.c:42` | Breakpoint en línea 42 de archivo.c |
| `next` | `n` | Ejecutar una línea (sin entrar en funciones) |
| `step` | `s` | Ejecutar una línea (entrando en funciones) |
| `continue` | `c` | Continuar hasta el siguiente breakpoint |
| `finish` | `fin` | Ejecutar hasta salir de la función actual |
| `print expr` | `p expr` | Imprimir valor de una expresión |
| `backtrace` | `bt` | Ver la pila de llamadas |
| `quit` | `q` | Salir de GDB |

## Flujo típico de una sesión

```
$ gdb ./programa
(gdb) break main          ← 1. Poner breakpoint
(gdb) run                 ← 2. Ejecutar
Breakpoint 1, main () at programa.c:5
(gdb) next                ← 3. Avanzar línea por línea
(gdb) print x             ← 4. Inspeccionar variables
$1 = 42
(gdb) continue            ← 5. Continuar ejecución
(gdb) quit                ← 6. Salir
```

## next vs step

```c
void foo() { printf("hola\n"); }

int main() {
    foo();    // ← cursor aquí
    return 0;
}
```

- **`next`**: ejecuta `foo()` completo, pasa a `return 0`.
- **`step`**: entra DENTRO de `foo()`, va a `printf("hola\n")`.

Regla: usa `next` para funciones que no te interesan, `step` para las que quieres inspeccionar.

## Información útil

```
(gdb) info breakpoints     ← Ver todos los breakpoints
(gdb) info locals          ← Ver variables locales
(gdb) info args            ← Ver argumentos de la función actual
(gdb) list                 ← Mostrar código fuente alrededor del cursor
(gdb) list 30              ← Mostrar código alrededor de línea 30
(gdb) where                ← Sinónimo de backtrace
```

## Eliminar breakpoints

```
(gdb) delete 1            ← Eliminar breakpoint número 1
(gdb) delete              ← Eliminar TODOS los breakpoints
(gdb) disable 2           ← Desactivar sin eliminar
(gdb) enable 2            ← Reactivar
```

## Atajos

- Presionar **Enter** sin escribir nada repite el último comando (muy útil con `next`).
- **Ctrl+C** interrumpe un programa que está ejecutándose (útil para bucles infinitos).
- **Ctrl+D** equivale a `quit`.
