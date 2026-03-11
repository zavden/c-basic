# Ejemplo 10: .gitignore

El archivo `gitignore_ejemplo.txt` contiene un `.gitignore` completo para proyectos C con CMake.

## Uso

```bash
# Copiar a tu proyecto como .gitignore
cp gitignore_ejemplo.txt /ruta/a/mi_proyecto/.gitignore
```

## Reglas de .gitignore

- `build/` — ignora todo el directorio build
- `*.o` — ignora todos los archivos .o
- `!importante.o` — excepción: NO ignorar importante.o
- `#` — comentario
- Línea vacía — separador (ignorada)

## ¿Qué NUNCA debe ir en git?

- Archivos compilados (`.o`, ejecutables)
- Directorio `build/`
- Archivos de IDE (`.vscode/`, `.idea/`)
- Archivos del sistema (`.DS_Store`)
- Secretos (API keys, passwords)
