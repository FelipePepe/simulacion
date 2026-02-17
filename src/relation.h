#ifndef RELATION_H
#define RELATION_H

#include "world.h"

typedef struct Relation {
    int town_a;
    int town_b;
    float trust;
    float trade;
    float tension;
    RelationState state;
    int tension_high_turns;
    int skirmish_turns;
    int stable_recovery_turns;
    int embargo_locked;
} Relation;

void relation_init(Relation* rel, int town_a, int town_b);
void relation_update_state(Relation* rel, Town* towns);
void relation_update_trade(Relation* rel);
void relation_apply_war_effects(Relation* rel, Town* towns);
const char* relation_state_name(RelationState state);

#endif // RELATION_H
