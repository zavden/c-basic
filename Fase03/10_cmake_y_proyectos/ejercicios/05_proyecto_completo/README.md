# RETO 05: Proyecto Completo desde Cero

## Enunciado

Crea un proyecto C completo con estructura profesional, CMake, scripts, y .gitignore.
El programa es un **procesador de texto** que lee un archivo y muestra estadísticas.

## Requisitos

### Estructura
```
05_proyecto_completo/
├── CMakeLists.txt
├── build.sh
├── run.sh
├── .gitignore
├── src/
│   ├── main.c
│   ├── file_reader.c
│   └── stats.c
├── include/
│   ├── file_reader.h
│   └── stats.h
└── assets/
    └── sample.txt
```

### Funcionalidad
- `file_reader.h/c`: función `char *leer_archivo(const char *ruta, long *tam)`
- `stats.h/c`: funciones:
  - `int contar_lineas(const char *texto)`
  - `int contar_palabras(const char *texto)`
  - `int contar_caracteres(const char *texto)`
  - `void imprimir_stats(const char *archivo, const char *texto)`
- `main.c`: recibe archivo como argv[1], lo carga, muestra estadísticas.

### CMakeLists.txt
- cmake_minimum_required, project, C_STANDARD 11
- add_executable con todos los .c
- target_include_directories a include/
- target_compile_options con -Wall -Wextra

### Scripts
- `build.sh`: compila con CMake
- `run.sh`: compila y ejecuta con argumentos

### .gitignore
- Ignorar build/, *.o, ejecutables

## Ejemplo de uso
```bash
./build.sh
./run.sh assets/sample.txt
```

## BONUS
- Agregar función que encuentre la palabra más larga.
- Agregar modo `-v` (verbose) que muestre estadísticas detalladas.
