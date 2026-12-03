#ifndef ENTITY_H
#define ENTITY_H

#include "utils.h"
#include "player.h"

typedef enum {
    ENT_TREE = 0,
    ENT_ROCK,
    ENT_HEAL,
    ENT_MONSTER
} EntityType;

typedef struct Entity {
    EntityType type;
    char symbol;
    int x, y;
    int hp, max_hp;
    int attack;
    int drop_item_id;
    int is_alive;
} Entity;

#define ENTITY_AREA_PERCENT      25

Entity *generate_entities(int map_width, int map_height, int floor_depth, int *out_count);
void free_entities(Entity **entities, int count);
void render_entities(Entity *entities, int count, char **cells);

#endif