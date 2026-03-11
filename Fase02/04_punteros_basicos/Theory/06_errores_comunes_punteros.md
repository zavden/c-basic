# Errores Comunes con Punteros

Los punteros son la herramienta más poderosa y más peligrosa de C. Aquí documentamos los errores que todo principiante comete (y que muchos profesionales siguen cometiendo).

## Error 1: Confundir `*` en declaración vs. `*` en uso

```c
int x = 42;
int *ptr = &x;    // Aquí * es parte de la DECLARACIÓN (ptr es un puntero)

*ptr = 100;       // Aquí * es DESREFERENCIA (escribe en la dirección apuntada)
```

Son dos significados distintos del mismo símbolo. Truco mental:
- En la declaración: `int *ptr` → "ptr es de tipo puntero-a-int"
- En el uso: `*ptr` → "ve a la dirección y dame/cambia el valor"

## Error 2: Olvidar el `&` al pasar a funciones

```c
void llenar(int *destino) {
    *destino = 42;
}

int main() {
    int x;
    llenar(x);     // ERROR: pasa el valor de x (basura), no su dirección
    llenar(&x);    // CORRECTO: pasa la dirección de x
}
```

Si olvidas el `&`, pasas un **valor entero** donde se esperaba una **dirección**. GCC con `-Wall` debería avisar de tipo incompatible.

## Error 3: Desreferenciar un puntero NULL

```c
int *ptr = NULL;
printf("%d\n", *ptr);  // CRASH: Segmentation fault
```

**Solución:** Siempre verifica antes de desreferenciar:
```c
if (ptr != NULL) {
    printf("%d\n", *ptr);
}
```

## Error 4: Usar un puntero sin inicializar

```c
int *ptr;          // ptr contiene BASURA (una dirección aleatoria)
printf("%d\n", *ptr);  // Comportamiento indefinido: puede crashear o no
```

**Solución:** Siempre inicializar:
```c
int *ptr = NULL;   // O asignarlo a una dirección válida inmediatamente
```

## Error 5: Devolver la dirección de una variable local

```c
int* crear_numero(void) {
    int local = 42;
    return &local;  // PELIGRO: local desaparece al salir de la función
}

int main() {
    int *ptr = crear_numero();
    printf("%d\n", *ptr);  // Comportamiento indefinido: la variable ya no existe
}
```

Cuando `crear_numero` retorna, la variable `local` se destruye (vivía en el stack de esa función). El puntero devuelto apunta a memoria que ya no es válida. Esto se llama **dangling pointer** (puntero colgante).

**Solución:** Usar memoria dinámica (`malloc`, que veremos en el módulo 07) o hacer que el llamante pase un puntero.

## Error 6: Tipos de puntero incompatibles

```c
float pi = 3.14f;
int *ptr = &pi;       // WARNING: tipo incorrecto
printf("%d\n", *ptr); // Lee 4 bytes de float como si fuera int: BASURA
```

Los bytes de un `float` tienen un formato completamente distinto a los de un `int`. Si apuntas con el tipo equivocado, la interpretación será errónea.

## Error 7: Confundir puntero con el valor

```c
int x = 42;
int *ptr = &x;

// Estas dos líneas hacen cosas MUY diferentes:
ptr = NULL;    // Cambia DÓNDE apunta ptr (ptr ya no apunta a x)
*ptr = 0;      // Cambia el VALOR en la dirección apuntada (cambia x a 0)
```

Una buena forma de recordarlo:
- Sin `*`: estás hablando del **puntero** (la dirección).
- Con `*`: estás hablando del **valor** al que apunta.

## Error 8: Doble desreferencia accidental

```c
int x = 42;
int *ptr = &x;

printf("%d\n", *ptr);   // 42 (correcto)
printf("%d\n", **ptr);  // ERROR: *ptr es 42, y 42 no es una dirección válida
```

`**ptr` solo tiene sentido si `ptr` es un puntero a puntero (`int **`). Si `ptr` es `int*`, una sola `*` basta.

## Lista de verificación antes de usar un puntero

1. ¿Está inicializado? (No es basura)
2. ¿No es `NULL`?
3. ¿Apunta a memoria que sigue viva? (No es una variable local que ya retornó)
4. ¿El tipo es compatible? (`int*` apunta a `int`, no a `float`)
5. ¿Estoy usando `*` para el valor y `sin *` para la dirección?
