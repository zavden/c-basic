# Condicionales: `if`, `else if`, `else`

## La estructura básica

En Python usas indentación para delimitar bloques. En C usas **llaves `{}`**:

```c
// Python:                    // C:
// if edad >= 18:             if (edad >= 18) {
//     print("Mayor")             printf("Mayor\n");
// else:                      } else {
//     print("Menor")             printf("Menor\n");
//                            }
```

Diferencias clave:
- La condición va **siempre entre paréntesis** `()`.
- El bloque de código va entre llaves `{}`.
- No hay dos puntos `:` después de la condición.

## `else if` (encadenar condiciones)

En Python es `elif`. En C es `else if` (dos palabras separadas):

```c
if (nota >= 90) {
    printf("Sobresaliente\n");
} else if (nota >= 70) {
    printf("Aprobado\n");
} else if (nota >= 50) {
    printf("Suficiente\n");
} else {
    printf("Reprobado\n");
}
```

## ¿Qué es verdadero y qué es falso?

Recordatorio del módulo anterior:
- **Falso** = `0` (cero, el valor numérico)
- **Verdadero** = cualquier valor distinto de cero

Esto significa que en C puedes escribir cosas como:

```c
int vidas = 3;
if (vidas) {           // equivale a: if (vidas != 0)
    printf("Sigues jugando\n");
}
```

## La trampa mortal: `=` vs `==`

```c
if (x = 5) {   // ¡ASIGNACIÓN! Asigna 5 a x, luego evalúa 5 (verdadero). SIEMPRE entra.
if (x == 5) {  // COMPARACIÓN. Solo entra si x vale 5.
```

GCC con `-Wall` te avisará de esto, pero es un error que ha causado bugs en software real durante décadas.

## Llaves opcionales (pero NO las omitas)

Si el bloque tiene una sola línea, C permite omitir las llaves:

```c
if (x > 0)
    printf("Positivo\n");  // Funciona, pero es peligroso
```

**Nunca hagas esto.** Si luego añades una segunda línea pensando que está dentro del `if`, no lo estará:

```c
if (x > 0)
    printf("Positivo\n");
    printf("Seguro\n");    // ¡SIEMPRE se ejecuta! No está dentro del if.
```

Pon llaves **siempre**, incluso para una sola línea. Es la convención profesional.
