#ifndef RENDERER_H
#define RENDERER_H

typedef struct {
  int ancho, alto;
  int frame_count;
  int inicializado;
} Renderer;

void renderer_init(Renderer *r, int ancho, int alto);
void renderer_destroy(Renderer *r);
void renderer_info(const Renderer *r);
void renderer_begin_frame(Renderer *r);
void renderer_end_frame(Renderer *r);

#endif
