#ifndef SIMULATION_H
#define SIMULATION_H

#include "world.h"

void simulation_step(World* world);
void simulation_apply_consumption(World* world);
void simulation_apply_production(World* world);
void simulation_apply_trade(World* world);
void simulation_update_relations(World* world);
void simulation_check_irreversibility(World* world);

#endif // SIMULATION_H
