#ifndef RENDERER_H
#define RENDERER_H

#include "world.h"
#include <SDL2/SDL.h>

typedef struct {
    SDL_Window* window;
    SDL_GLContext gl_context;
    int width;
    int height;
    unsigned int shader_program;
    unsigned int vao;
    unsigned int vbo;
} Renderer;

int renderer_init(Renderer* renderer, int width, int height);
void renderer_destroy(Renderer* renderer);
void renderer_clear(Renderer* renderer);
void renderer_draw(Renderer* renderer, World* world, int selected_town, int selected_relation);
void renderer_present(Renderer* renderer);

#endif // RENDERER_H
