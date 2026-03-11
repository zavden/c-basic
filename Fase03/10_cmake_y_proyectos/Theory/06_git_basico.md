# Git Básico: Control de Versiones

## ¿Qué es Git?

Git guarda **instantáneas** (commits) de tu proyecto. Puedes volver a cualquier versión anterior, ver qué cambió, y colaborar con otros.

## Flujo básico

```
Editar → git add → git commit → Repetir
```

## Comandos esenciales

### Iniciar un repositorio

```bash
cd mi_proyecto/
git init                    # Crea el repositorio (carpeta .git/)
```

### Ver estado

```bash
git status                  # ¿Qué archivos cambiaron?
git diff                    # ¿Qué líneas cambiaron?
git diff archivo.c          # Cambios en un archivo específico
```

### Agregar archivos al staging

```bash
git add archivo.c           # Agregar un archivo
git add src/                # Agregar un directorio completo
git add .                   # Agregar TODO (cuidado con build/)
```

### Crear un commit

```bash
git commit -m "Implementar función vec3_sumar"
```

Un buen mensaje de commit:
- Describe **qué** se hizo, no **cómo**.
- Empieza con verbo en infinitivo: "Agregar", "Corregir", "Refactorizar".
- Es corto (50 chars máximo para la primera línea).

### Ver historial

```bash
git log                     # Historial completo
git log --oneline           # Una línea por commit
git log -n 5                # Últimos 5 commits
git log --graph             # Con gráfico de ramas
```

## .gitignore

Archivo que lista patrones de archivos que Git debe **ignorar**:

```gitignore
# Archivos compilados
build/
*.o
*.d

# Ejecutables sin extensión (Linux)
mi_programa

# Archivos del editor
*.swp
*~
.vscode/

# Archivos del sistema
.DS_Store
```

**Regla**: nunca subir archivos generados (build/, *.o, ejecutables). Solo código fuente.

## .gitignore para proyectos C con CMake

```gitignore
# Build
build/
cmake-build-*/

# Objetos y ejecutables
*.o
*.d
*.out

# Editor
.vscode/
.idea/
*.swp

# Sistema
.DS_Store
Thumbs.db
```

## Comparación con Python

En Python no tienes archivos compilados, pero sí:
```gitignore
# Python
__pycache__/
*.pyc
.venv/
dist/
*.egg-info/
```

En C, el equivalente es build/, *.o, y los ejecutables.

## Flujo típico de trabajo

```bash
# 1. Escribir código
vim src/renderer.c

# 2. Compilar y probar
./build.sh
./build/mi_programa

# 3. Ver qué cambió
git status
git diff

# 4. Guardar los cambios
git add src/renderer.c
git commit -m "Implementar renderizado de triángulos"

# 5. Repetir
```

## Resumen de comandos

| Comando | Acción |
|---------|--------|
| `git init` | Crear repositorio |
| `git status` | Ver estado actual |
| `git add <archivo>` | Preparar para commit |
| `git commit -m "msg"` | Guardar snapshot |
| `git log --oneline` | Ver historial |
| `git diff` | Ver cambios no guardados |
