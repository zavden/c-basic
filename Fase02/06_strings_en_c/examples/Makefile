CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_string_basico 02_terminador_nulo 03_strlen_vs_sizeof 04_comparar_strings 05_copiar_strings 06_concatenar_strings 07_string_mutable 08_string_literal_peligro 09_leer_con_fgets 10_snprintf_formatear 11_buscar_en_string 12_recorrer_string_puntero 13_strtok_separar 14_conversion_numeros 15_errores_comunes_strings

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
