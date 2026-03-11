# Funciones en C

## Anatomía de una función

```c
tipo_retorno nombre(tipo_param1 param1, tipo_param2 param2) {
    // cuerpo
    return valor;
}
```

Comparación directa con Python:

```python
# Python: los tipos son opcionales
def sumar(a, b):
    return a + b
```

```c
// C: los tipos son OBLIGATORIOS (parámetros Y retorno)
int sumar(int a, int b) {
    return a + b;
}
```

## `void`: Funciones que no devuelven nada

En Python, una función sin `return` devuelve `None`. En C, usas `void` como tipo de retorno para indicar explícitamente que no devuelve nada:

```c
void saludar(void) {
    printf("Hola!\n");
    // No hay return (o puedes poner: return;)
}
```

El `void` entre paréntesis indica que la función no recibe parámetros. En C, escribir `saludar()` (paréntesis vacíos) tiene un significado diferente: acepta *cualquier* número de argumentos (herencia de C antiguo). Siempre usa `void` si no hay parámetros.

## Paso por valor

Esta es la limitación más importante de las funciones en C (hasta que veamos punteros):

```c
void duplicar(int x) {
    x = x * 2;  // Modifica la COPIA local, no la variable original
}

int main() {
    int numero = 5;
    duplicar(numero);
    printf("%d\n", numero);  // Imprime 5, NO 10
    return 0;
}
```

Cuando llamas a `duplicar(numero)`, C **copia** el valor de `numero` en el parámetro `x`. Modificar `x` dentro de la función no afecta a `numero`. Esto se llama **paso por valor** y es el comportamiento por defecto de C.

En la Fase 2 veremos cómo usar **punteros** para modificar variables desde funciones (paso por referencia).

## Prototipos de función (declaración adelantada)

En Python puedes definir funciones en cualquier orden. En C, el compilador lee de arriba a abajo. Si llamas a una función antes de definirla, el compilador no la conoce:

```c
int main() {
    saludar();  // ERROR: el compilador no sabe qué es 'saludar' todavía
    return 0;
}

void saludar(void) {
    printf("Hola\n");
}
```

Solución: declarar un **prototipo** (solo la firma, sin cuerpo) antes de `main`:

```c
void saludar(void);  // Prototipo: le dice al compilador "esta función existe"

int main() {
    saludar();  // OK: el compilador ya sabe la firma
    return 0;
}

void saludar(void) {  // Definición completa
    printf("Hola\n");
}
```

Los prototipos son el puente hacia la compilación multi-archivo (`.h` headers) que veremos en este mismo módulo.

## Scope (alcance de variables)

Las variables declaradas dentro de una función (o dentro de un bloque `{}`) solo existen dentro de ese bloque:

```c
void funcion_a(void) {
    int x = 10;  // x solo existe aquí dentro
}

void funcion_b(void) {
    // printf("%d", x);  // ERROR: x no existe en este scope
}
```

Esto es idéntico al scope de Python, pero más estricto: en C, incluso un bloque `if` o `for` crea su propio scope:

```c
for (int i = 0; i < 5; i++) {
    // 'i' solo existe aquí
}
// printf("%d", i);  // ERROR: 'i' ya no existe
```
