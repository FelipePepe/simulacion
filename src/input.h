#ifndef INPUT_H
#define INPUT_H

#include "world.h"
#include <SDL2/SDL.h>

typedef struct {
    int selected_town;
    int selected_relation;
    int quit;
    int help_mode;
    char help_resource;
} InputState;

void input_init(InputState* state);
void input_handle_event(InputState* state, SDL_Event* event, World* world);
void input_apply_help(InputState* state, World* world, int target_town);
void input_apply_pact(InputState* state, World* world);
void input_apply_close_borders(InputState* state, World* world);

#endif // INPUT_H
