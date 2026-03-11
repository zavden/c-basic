#!/bin/bash
# Referencia de comandos Git para proyectos C
# NO ejecutar este script directamente. Es solo documentación.
# Leer los comentarios y copiar los comandos que necesites.

echo "=== REFERENCIA GIT ==="
echo "Este script es solo documentación."
echo "Lee los comentarios dentro del archivo."
exit 0

# ============================================
# 1. CONFIGURACIÓN INICIAL (una sola vez)
# ============================================

# Tu nombre y email (aparecen en cada commit)
git config --global user.name "Tu Nombre"
git config --global user.email "tu@email.com"

# Editor para mensajes de commit
git config --global core.editor "nano"  # o vim, code, etc.

# ============================================
# 2. CREAR REPOSITORIO
# ============================================

# Iniciar un repo nuevo
cd mi_proyecto/
git init
git add .
git commit -m "Commit inicial"

# ============================================
# 3. FLUJO DIARIO
# ============================================

# Ver qué cambió
git status              # Resumen: qué archivos cambiaron
git diff                # Ver cambios línea por línea
git diff src/main.c     # Solo un archivo

# Preparar cambios para commit
git add src/main.c      # Un archivo
git add src/             # Todo un directorio
git add .                # TODO (cuidado: revisar .gitignore)

# Guardar cambios
git commit -m "Implementar renderizado de triángulos"

# ============================================
# 4. VER HISTORIAL
# ============================================

git log                  # Historial completo
git log --oneline        # Una línea por commit
git log -n 5             # Últimos 5
git log --graph          # Con gráfico visual
git log --stat           # Con archivos modificados

# ============================================
# 5. DESHACER CAMBIOS
# ============================================

# Descartar cambios en un archivo (PELIGRO: pierde los cambios)
git checkout -- src/main.c

# Quitar un archivo del staging (después de git add)
git reset HEAD src/main.c

# ============================================
# 6. BUENOS MENSAJES DE COMMIT
# ============================================

# BIEN:
# "Agregar función de carga de shaders WGSL"
# "Corregir leak de memoria en renderer_destroy"
# "Refactorizar pipeline para soportar múltiples formatos"

# MAL:
# "fix"
# "cambios"
# "asdf"
# "WIP" (work in progress)
