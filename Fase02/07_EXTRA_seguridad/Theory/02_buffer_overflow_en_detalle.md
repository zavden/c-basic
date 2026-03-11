# Buffer Overflow en Detalle

## Anatomía del stack

Cuando llamas a una función, el stack almacena en orden:

```
Dirección alta
┌─────────────────────┐
│  Argumentos          │  Parámetros de la función
├─────────────────────┤
│  Dirección de retorno│  ← A dónde volver cuando la función termine
├─────────────────────┤
│  Frame pointer (RBP) │  ← Base del frame actual
├─────────────────────┤
│  Variables locales   │  ← Tus buffers y variables
│  char buffer[8]      │
│  int x               │
├─────────────────────┤
│  (siguiente frame)   │
Dirección baja
```

## Cómo funciona el exploit

```c
void vulnerable() {
    char buffer[8];
    gets(buffer);  // Lee sin límite
}
```

Si el usuario escribe `"AAAAAAAAAAAABBBBCCCC"`:

```
┌─────────────────────┐
│  CCCC                │  ← Dirección de retorno SOBRESCRITA
├─────────────────────┤
│  BBBB                │  ← Frame pointer SOBRESCRITO
├─────────────────────┤
│  AAAAAAAA            │  ← buffer (8 bytes, OK)
├─────────────────────┤
```

Cuando la función retorna, el CPU salta a la dirección `CCCC` en vez de al llamante. Si el atacante controla esos bytes, puede redirigir la ejecución a su propio código.

## Stack smashing

El término "stack smashing" se refiere a corromper el stack mediante buffer overflow. GCC incluye protección con **stack canaries**:

```
┌─────────────────────┐
│  Dirección de retorno│
├─────────────────────┤
│  CANARIO (valor      │  ← Valor aleatorio puesto por el compilador
│  secreto aleatorio)  │     Si cambia, el programa aborta
├─────────────────────┤
│  buffer[8]           │
├─────────────────────┤
```

Si el overflow sobrescribe el canario, el programa detecta la corrupción y aborta con `*** stack smashing detected ***` en vez de ejecutar código del atacante.

## Activar protecciones del compilador

```bash
# Stack canaries (activado por defecto en la mayoría de distros)
gcc -fstack-protector-strong programa.c

# Stack canaries para TODAS las funciones (más lento pero más seguro)
gcc -fstack-protector-all programa.c

# Posición independiente (para ASLR completo)
gcc -fPIE -pie programa.c

# Stack no ejecutable (NX bit, activado por defecto)
gcc -z noexecstack programa.c

# Todas las protecciones juntas
gcc -Wall -Wextra -fstack-protector-strong -fPIE -pie -z noexecstack -D_FORTIFY_SOURCE=2 programa.c
```

## Tipos de buffer overflow

| Tipo | Dónde | Impacto |
|------|-------|---------|
| Stack overflow | Variables locales | Sobrescribir dirección de retorno |
| Heap overflow | Memoria de malloc | Corromper metadatos del heap |
| Off-by-one | Un byte más allá | Corromper frame pointer parcialmente |
| Buffer over-read | Leer más allá | Fuga de información (Heartbleed) |

## Prevención

1. **Nunca uses `gets()`** — eliminada en C11
2. **Usa `fgets()` con tamaño** para leer input
3. **Usa `snprintf()` en vez de `sprintf()`**
4. **Usa `strncpy()`/`strncat()` con tamaño** — y pon `\0` manual
5. **Verifica todos los tamaños** antes de copiar
6. **Activa `-fstack-protector-strong`** al compilar
7. **Usa `-D_FORTIFY_SOURCE=2`** para checks en runtime de funciones estándar
