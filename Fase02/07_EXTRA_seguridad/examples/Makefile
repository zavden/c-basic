CC=gcc
CFLAGS=-Wall -Wextra -Wpedantic -std=c11 -Wformat=2 -Wformat-security
BINS=01_buffer_overflow_stack 02_gets_vs_fgets 03_format_string_vuln 04_integer_overflow 05_validar_entrada_numeros 06_validar_indices 07_strcpy_vs_snprintf 08_null_check_pattern 09_const_correctness 10_dangling_pointer 11_safe_malloc_wrapper 12_stack_canary 13_sanitizer_demo 14_defensive_function 15_compilacion_segura

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

# Compilar con sanitizers para testing
debug: CFLAGS += -g -fsanitize=address,undefined -fno-omit-frame-pointer
debug: all

clean:
	rm -f $(BINS)
