# Flujo Profesional de Depuración

## El método científico aplicado a bugs

1. **Observar**: ¿qué hace el programa? ¿qué debería hacer?
2. **Hipótesis**: ¿qué podría causar el comportamiento incorrecto?
3. **Experimentar**: usar GDB para verificar la hipótesis.
4. **Concluir**: ¿se confirmó? Si no, nueva hipótesis.

## Flujo paso a paso

```
1. Reproducir el bug (¿es consistente?)
2. Compilar con -g -O0
3. Ejecutar en GDB
4. Si crashea → bt (backtrace) → identificar línea y variables
5. Si no crashea → poner breakpoints en la zona sospechosa
6. Inspeccionar variables con print
7. Avanzar con next/step hasta encontrar dónde diverge
8. Identificar la causa raíz
9. Corregir y verificar
```

## Tipos de bugs y estrategias

### Crash (segfault)
```
Estrategia: run → bt → frame → print
Tiempo típico: 5 minutos
```
GDB te dice exactamente dónde crasheó. Solo necesitas entender por qué.

### Bug lógico (resultado incorrecto)
```
Estrategia: break en la zona → next → print variables → comparar con lo esperado
Tiempo típico: 15-30 minutos
```
Requiere saber qué valor deberían tener las variables en cada paso.

### Bucle infinito
```
Estrategia: run → Ctrl+C → bt → print variables del bucle → watch condición
Tiempo típico: 5-10 minutos
```

### Memory leak (no crashea pero consume memoria)
```
Estrategia: usar Valgrind (Módulo 12) + GDB para inspeccionar
```

### Bug intermitente (a veces falla, a veces no)
```
Estrategia: breakpoint condicional + ejecutar muchas veces
Más difícil. A menudo causado por memoria no inicializada.
```

## Tips prácticos

### 1. Empieza por el backtrace
Siempre. Antes de hacer cualquier otra cosa después de un crash.

### 2. Lee los argumentos de las funciones en el backtrace
`func(ptr=0x0)` te dice que ptr es NULL. Ya tienes la causa.

### 3. Usa `display` en bucles
```
(gdb) display i
(gdb) display arr[i]
```
Así ves los valores en cada iteración sin escribir `print` cada vez.

### 4. Breakpoints con comandos para "logging"
```
(gdb) break 50
(gdb) commands
> printf "i=%d, suma=%d\n", i, suma
> continue
> end
```
Equivale a agregar `printf` sin recompilar.

### 5. Usa `finish` para salir de funciones
Si entraste con `step` a una función que no te interesa, `finish` ejecuta hasta que retorne.

### 6. Ctrl+C no mata el programa en GDB
Lo pausa. Puedes inspeccionar el estado y luego `continue`.

## Checklist de depuración

- [ ] ¿Compilé con `-g -O0`?
- [ ] ¿Puedo reproducir el bug consistentemente?
- [ ] ¿Revisé el backtrace después del crash?
- [ ] ¿Verifiqué los argumentos en cada frame?
- [ ] ¿Usé `print` para comparar valores reales vs esperados?
- [ ] ¿La corrección soluciona la causa raíz (no solo el síntoma)?
- [ ] ¿Probé con otros inputs para verificar que no hay más bugs?

## GDB vs printf debugging

| Aspecto | printf | GDB |
|---------|--------|-----|
| Recompilar | Sí, cada cambio | No |
| Velocidad | Rápido para bugs simples | Rápido para bugs complejos |
| Información | Solo lo que imprimiste | Todo: variables, memoria, stack |
| Bucles infinitos | No ayuda (no imprime) | Ctrl+C + bt |
| Segfaults | No llega al printf | bt muestra exactamente dónde |

**Recomendación**: usa `printf` para verificaciones rápidas, GDB para bugs que no entiendes.
