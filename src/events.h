#ifndef EVENTS_H
#define EVENTS_H

#include "world.h"

void events_process_random(World* world);
uint32_t rng_next(uint32_t* state);
int rng_chance(uint32_t* state, int percent);

#endif // EVENTS_H
