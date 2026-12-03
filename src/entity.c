#include <stdio.h>
#include <stdlib.h>
#include "entity.h"

Entity *generate_entities(int map_width, int map_height, int floor_depth, int *out_count) {
    int area = map_width * map_height;
    int count = area * ENTITY_AREA_PERCENT / 100;
    if (count < 1) count = 1;

    Entity *entities = malloc(count * sizeof(Entity));
    if (entities == NULL) {
        *out_count = 0;
        return NULL;
    }

    for (int i = 0; i < count; i++) {
        Entity *e = &entities[i];
        e->is_alive = 1;
        e->x = e->y = -1;
        e->attack = 0;

        int r = rand() % 100;
        if (r < 45) {
            e->type = ENT_TREE;
            e->symbol = TREE;
            e->hp = e->max_hp = 10;
            e->drop_item_id = 1; // Дерево
        } else if (r < 75) {
            e->type = ENT_ROCK;
            e->symbol = STONE;
            e->hp = e->max_hp = 15;
            e->drop_item_id = 2; // Камень
        } else if (r < 85) {
            e->type = ENT_HEAL;
            e->symbol = '+';
            e->hp = e->max_hp = 20;
            e->drop_item_id = 0; // Пусто
        } else {
            e->type = ENT_MONSTER;
            e->symbol = 'M';
            e->hp = e->max_hp = 20;
            e->drop_item_id = -1; // Решим позже
        }
    }
    *out_count = count;
    return entities;
}

void free_entities(Entity **entities, int count) {
    (void)count;
    if (*entities == NULL) return;
    printf("Память массива сущностей по адресу %p освобождена\n", (void*)*entities);
    free(*entities);
    *entities = NULL;
}

void render_entities(Entity *entities, int count, char **cells) {
    for (int i = 0; i < count; i++) {
        if (entities[i].is_alive && entities[i].x >= 0) {
            cells[entities[i].y][entities[i].x] = entities[i].symbol;
        }
    }
}