# Breakpoints Avanzados

## Breakpoint condicional

Se detiene solo si se cumple una condición:

```
(gdb) break 25 if i == 50
(gdb) break proceso if resultado < 0
(gdb) break main.c:100 if ptr == 0
```

Muy útil en bucles: en vez de pulsar `continue` 49 veces, defines la condición exacta.

## Agregar condición a breakpoint existente

```
(gdb) break 25                ← Breakpoint #1 en línea 25
(gdb) condition 1 i == 50     ← Ahora solo se activa si i==50
(gdb) condition 1             ← Quitar la condición (siempre se activa)
```

## Breakpoint temporal

Se activa solo una vez y se elimina automáticamente:

```
(gdb) tbreak main             ← Se detiene en main una sola vez
(gdb) tbreak 42               ← Temporal en línea 42
```

## Ignorar N veces

```
(gdb) break 30                ← Breakpoint #2
(gdb) ignore 2 99             ← Ignorar las primeras 99 veces
                               ← Se activa en la iteración 100
```

## Breakpoint con comando automático

Ejecutar comandos automáticamente cuando se activa un breakpoint:

```
(gdb) break 30
(gdb) commands 1
> print i
> print arr[i]
> continue
> end
```

Ahora cada vez que pasa por línea 30, imprime `i` y `arr[i]` y continúa automáticamente. Es como agregar `printf` temporales sin recompilar.

## Watchpoints

Se activan cuando una variable **cambia de valor** (no en una línea específica):

```
(gdb) watch x               ← Hardware watchpoint
(gdb) rwatch x              ← Se activa al LEER x
(gdb) awatch x              ← Se activa al leer O escribir x
```

Limitación: los hardware watchpoints son limitados (normalmente 4). Si necesitas más, GDB usa software watchpoints que son mucho más lentos.

## Catchpoints

Capturar eventos del sistema:

```
(gdb) catch throw            ← Capturar excepciones C++ (no aplica en C)
(gdb) catch syscall write    ← Capturar llamadas al sistema
(gdb) catch signal SIGSEGV   ← Capturar señales
```

En C puro, el más útil es capturar señales para diagnosticar crashes.

## Listar y gestionar

```
(gdb) info breakpoints       ← Ver todos
Num  Type          Disp  Enb  Address    What
1    breakpoint    keep  y    0x...      in main at prog.c:5
2    hw watchpoint keep  y              x

(gdb) disable 1              ← Desactivar sin eliminar
(gdb) enable 1               ← Reactivar
(gdb) delete 2               ← Eliminar permanentemente
(gdb) clear main             ← Eliminar breakpoints en main
```

## Resumen de tipos

| Tipo | Cuándo se activa | Comando |
|------|-----------------|---------|
| Breakpoint | Al llegar a una línea/función | `break` |
| Breakpoint condicional | Al llegar Y cumplir condición | `break ... if ...` |
| Temporal | Una sola vez | `tbreak` |
| Watchpoint | Cuando una variable cambia | `watch` |
| Catchpoint | Evento del sistema | `catch` |
