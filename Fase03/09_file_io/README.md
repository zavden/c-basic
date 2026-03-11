# 09_file_io — Entrada y Salida de Archivos

*Leer, escribir, y manipular archivos en C. El patrón de carga de shaders para WebGPU.*

## Contenido

### Teoría (`Theory/`)
1. `01_fopen_fclose.md` — Abrir/cerrar archivos, modos, verificar NULL, texto vs binario
2. `02_lectura_texto.md` — fgets, fscanf, fgetc, patrón fgets+sscanf, EOF
3. `03_escritura_texto.md` — fprintf, fputs, fputc, modos w/a, buffering, stdout/stderr
4. `04_archivos_binarios.md` — fread/fwrite, structs en binario, portabilidad, texto vs binario
5. `05_leer_archivo_completo.md` — Patrón fseek+ftell+malloc+fread, carga de shaders
6. `06_errores_y_buenas_practicas.md` — Errores comunes, goto cleanup, perror, checklist

### Ejemplos (`ejemplos/`)
15 ejemplos resueltos: desde fopen/fclose hasta logging, copia de archivos, y carga de shaders.

### Ejercicios (`ejercicios/`)
5 retos: mini wc, invertir líneas, base de datos binaria, mini grep, cargar shader WGSL.
