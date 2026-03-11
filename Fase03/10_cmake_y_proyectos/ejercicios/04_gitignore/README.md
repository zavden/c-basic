# RETO 04: Crear un .gitignore para proyecto C

## Enunciado

Crea un archivo `.gitignore` adecuado para un proyecto C con CMake.

## Requisitos

El `.gitignore` debe ignorar:

1. **Build**: `build/`, `cmake-build-*/`
2. **Compilados**: `*.o`, `*.d`, `*.a`, `*.so`
3. **Ejecutables**: (especificar los nombres de tus ejecutables)
4. **IDE/Editor**: `.vscode/`, `.idea/`, `*.swp`, `*~`
5. **Sistema**: `.DS_Store`, `Thumbs.db`

## Pasos

1. Crea el archivo `.gitignore` en este directorio.
2. Verifica que `git status` no muestre archivos que deberían estar ignorados.
3. Experimenta: crea un archivo `test.o` y verifica que `git status` lo ignora.

## BONUS

- Agregar reglas para archivos temporales de Valgrind.
- Agregar excepción para un `.o` específico que SÍ quieras en git (usa `!`).

## Pista

Ver ejemplo `10_gitignore/gitignore_ejemplo.txt`.
