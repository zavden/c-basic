CC=gcc
CFLAGS=-Wall -Wextra -std=c11
BINS=01_array_basico 02_array_y_direccion 03_aritmetica_punteros 04_equivalencia_indice_puntero 05_recorrer_con_punteros 06_pasar_array_funcion 07_tamano_array_en_funcion 08_array_2d 09_array_como_buffer 10_puntero_a_funcion 11_callback_simple 12_qsort_callback 13_array_de_punteros 14_limites_y_overflow 15_typedef_puntero_funcion

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(BINS)
