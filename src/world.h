#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>

#define NUM_TOWNS 3
#define NUM_RELATIONS 3
#define LOG_SIZE 10
#define LOG_LENGTH 128

// Forward declarations
typedef struct Town Town;
typedef struct Relation Relation;

typedef enum {
    NEUTRAL,
    ALLIANCE,
    EMBARGO,
    SKIRMISH,
    WAR
} RelationState;

typedef struct {
    Town towns[NUM_TOWNS];
    Relation relations[NUM_RELATIONS];
    int turn;
    uint32_t rng_state;
    char log[LOG_SIZE][LOG_LENGTH];
    int log_index;
} World;

void world_init(World* world, uint32_t seed);
void world_destroy(World* world);
void world_add_log(World* world, const char* message);
const char* world_get_log(World* world, int index);

#endif // WORLD_H
