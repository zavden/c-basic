CC=gcc
CFLAGS=-Wall -Wextra -std=c11
EJEMPLOS_DIR=ejemplos
EJERCICIOS_DIR=ejercicios

EJEMPLOS=01_fopen_fclose 02_leer_linea_por_linea 03_fprintf_escritura 04_fscanf_lectura 05_fgetc_caracter 06_modos_apertura 07_fread_fwrite_binario 08_fseek_ftell 09_leer_archivo_completo 10_perror_y_errno 11_leer_config 12_copiar_archivo 13_append_log 14_stdin_stdout_stderr 15_resumen_file_io

EJERCICIOS=01_contar_lineas_palabras 02_invertir_lineas 03_guardar_structs_binario 04_buscar_en_archivo 05_cargar_shader

EJEMPLO_BINS=$(addprefix $(EJEMPLOS_DIR)/,$(EJEMPLOS))
EJERCICIO_BINS=$(addprefix $(EJERCICIOS_DIR)/,$(EJERCICIOS))

all: $(EJEMPLO_BINS) $(EJERCICIO_BINS)

$(EJEMPLOS_DIR)/%: $(EJEMPLOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

$(EJERCICIOS_DIR)/%: $(EJERCICIOS_DIR)/%.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(EJEMPLO_BINS) $(EJERCICIO_BINS)