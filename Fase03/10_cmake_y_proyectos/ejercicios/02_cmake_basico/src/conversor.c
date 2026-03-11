#include "conversor.h"

float celsius_a_fahrenheit(float c) { return c * 9.0f / 5.0f + 32.0f; }
float fahrenheit_a_celsius(float f) { return (f - 32.0f) * 5.0f / 9.0f; }
float km_a_millas(float km) { return km * 0.621371f; }
float millas_a_km(float mi) { return mi / 0.621371f; }
float kg_a_libras(float kg) { return kg * 2.20462f; }
