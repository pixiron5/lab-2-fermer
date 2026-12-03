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
    int defense;       // <-- НОВОЕ
    int drop_item_id;
    int gold_reward;   // <-- НОВОЕ
    int crit_chance;   // <-- НОВОЕ
    int dodge_chance;  // <-- НОВОЕ
    int is_alive;
} Entity;

#define ENTITY_AREA_PERCENT      25
#define ENTITY_GROWTH_FACTOR     1.3f  // <-- НОВОЕ
#define ENTITY_BASE_TREE_HP      10    // <-- НОВОЕ
#define ENTITY_BASE_ROCK_HP      15    // <-- НОВОЕ
#define ENTITY_BASE_HEAL_HP      20    // <-- НОВОЕ
#define ENTITY_BASE_MONSTER_HP   20    // <-- НОВОЕ
#define ENTITY_BASE_MONSTER_ATK  4     // <-- НОВОЕ
#define ENTITY_BASE_MONSTER_DEF  1     // <-- НОВОЕ
#define ENTITY_BASE_MONSTER_GOLD 15    // <-- НОВОЕ
#define ENTITY_TREE_DROP_ID      1     // <-- НОВОЕ
#define ENTITY_ROCK_DROP_ID      2     // <-- НОВОЕ
#define ENTITY_MONSTER_CRIT      10    // <-- НОВОЕ
#define ENTITY_MONSTER_DODGE     5     // <-- НОВОЕ
#define ENTITY_MAX_EVENTS_LEN    256   // <-- НОВОЕ

Entity *generate_entities(int map_width, int map_height, int floor_depth, int *out_count);
void free_entities(Entity **entities, int count);
void render_entities(Entity *entities, int count, char **cells);
Entity *find_entity_at(Entity *entities, int count, int x, int y);
void entity_interact(Player *player, Entity *entities, int count,
                     int hero_x, int hero_y, char direction,
                     char item_names[][MAX_NAME_LEN], char *last_event,
                     int *res_destroyed, int *monsters_killed,
                     int *hero_moved, char **cells);
void write_adventure_report(const char *player_name, int day, int floor,
                            int res_destroyed, int monsters_killed);                     
#endif