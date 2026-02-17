#ifndef TOWN_H
#define TOWN_H

typedef struct {
    char name[32];
    float water;
    float food;
    float energy;
    float stability;
    float prosperity;
    float aggression;
    int low_resource_turns;
} Town;

void town_init(Town* town, const char* name);
void town_consume_resources(Town* town, float prosperity_factor);
void town_produce_resources(Town* town, float penalty_factor);
int town_has_critical_resources(Town* town);
void town_apply_crisis(Town* town);
void town_send_help(Town* from, Town* to, char resource_type, float amount);

#endif // TOWN_H
