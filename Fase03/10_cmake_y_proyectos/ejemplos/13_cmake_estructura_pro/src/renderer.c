#include <stdio.h>
#include "renderer.h"

void renderer_init(Renderer *r, int ancho, int alto) {
  r->ancho = ancho;
  r->alto = alto;
  r->frame_count = 0;
  r->inicializado = 1;
  printf("Renderer inicializado: %dx%d\n", ancho, alto);
}

void renderer_destroy(Renderer *r) {
  printf("Renderer destruido (frames: %d)\n", r->frame_count);
  r->inicializado = 0;
}

void renderer_info(const Renderer *r) {
  printf("Renderer: %dx%d, frames=%d, %s\n",
         r->ancho, r->alto, r->frame_count,
         r->inicializado ? "OK" : "no inicializado");
}

void renderer_begin_frame(Renderer *r) {
  r->frame_count++;
  printf("Frame %d: begin\n", r->frame_count);
}

void renderer_end_frame(Renderer *r) {
  printf("Frame %d: end\n", r->frame_count);
}
