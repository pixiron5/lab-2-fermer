#include <stdio.h>
#include <stdlib.h>
#include "entity.h"
#include <string.h>

Entity *generate_entities(int map_width, int map_height, int floor_depth, int *out_count) {
    int area = map_width * map_height;
    int count = area * ENTITY_AREA_PERCENT / 100;
    if (count < 1) count = 1;

    Entity *entities = malloc(count * sizeof(Entity));
    if (entities == NULL) {
        *out_count = 0;
        return NULL;
    }

    float mult = 1.0f;
    for (int i = 1; i < floor_depth; i++) mult *= ENTITY_GROWTH_FACTOR;

    for (int i = 0; i < count; i++) {
        Entity *e = &entities[i];
        e->is_alive = 1;
        e->crit_chance = 0;
        e->dodge_chance = 0;
        e->gold_reward = 0;
        e->defense = 0;

        int r = rand() % 100;
        if (r < 45) {
            e->type = ENT_TREE;
            e->symbol = TREE;
            e->hp = e->max_hp = (int)(ENTITY_BASE_TREE_HP * mult);
            e->attack = 0;
            e->drop_item_id = ENTITY_TREE_DROP_ID;
        } else if (r < 75) {
            e->type = ENT_ROCK;
            e->symbol = STONE;
            e->hp = e->max_hp = (int)(ENTITY_BASE_ROCK_HP * mult);
            e->attack = 0;
            e->drop_item_id = ENTITY_ROCK_DROP_ID;
        } else if (r < 85) {
            e->type = ENT_HEAL;
            e->symbol = '+';
            e->hp = e->max_hp = (int)(ENTITY_BASE_HEAL_HP * mult);
            e->attack = 0;
            e->drop_item_id = 0;
        } else {
            e->type = ENT_MONSTER;
            e->symbol = 'M';
            e->hp = e->max_hp = (int)(ENTITY_BASE_MONSTER_HP * mult);
            e->attack = (int)(ENTITY_BASE_MONSTER_ATK * mult);
            e->defense = (int)(ENTITY_BASE_MONSTER_DEF * mult);
            e->gold_reward = (int)(ENTITY_BASE_MONSTER_GOLD * mult);
            e->drop_item_id = -1;
            e->crit_chance = ENTITY_MONSTER_CRIT;
            e->dodge_chance = ENTITY_MONSTER_DODGE;
        }
        e->x = e->y = -1;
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

static int roll_percent(void) {
    return rand() % 100;
}

static int calc_damage(int atk, int def) {
    int dmg = atk - def / 2;
    return (dmg < 1) ? 1 : dmg;
}

Entity *find_entity_at(Entity *entities, int count, int x, int y) {
    for (int i = 0; i < count; i++) {
        if (entities[i].is_alive && entities[i].x == x && entities[i].y == y)
            return &entities[i];
    }
    return NULL;
}

void entity_interact(Player *player, Entity *entities, int count,
                     int hero_x, int hero_y, char direction,
                     char item_names[][MAX_NAME_LEN], char *last_event,
                     int *res_destroyed, int *monsters_killed,
                     int *hero_moved, char **cells) {
    *hero_moved = 0;
    int tx = hero_x, ty = hero_y;
    if (direction == 'W' || direction == 'w') ty--;
    else if (direction == 'S' || direction == 's') ty++;
    else if (direction == 'A' || direction == 'a') tx--;
    else if (direction == 'D' || direction == 'd') tx++;

    Entity *e = find_entity_at(entities, count, tx, ty);
    if (e == NULL) return;

    if (e->type == ENT_HEAL) {
        int heal_hp = e->max_hp / 2;
        int heal_st = e->max_hp / 4;
        player->hp += heal_hp;
        if (player->hp > player->max_hp) player->hp = player->max_hp;
        player->stamina += heal_st;
        if (player->stamina > player->max_stamina) player->stamina = player->max_stamina;
        player->stats.medkits_collected++;
        e->is_alive = 0;
        cells[e->y][e->x] = FLOOR;
        sprintf(last_event, "Вы подобрали аптечку: +%d HP, +%d выносливости.", heal_hp, heal_st);
        *hero_moved = 1;
        return;
    }

    player->stamina -= 2;
    if (player->stamina < 0) player->stamina = 0;

    if (e->dodge_chance > 0 && roll_percent() < e->dodge_chance) {
        sprintf(last_event, "Промах! Объект уклонился.");
        return;
    }

    int dmg = calc_damage(player->attack, e->defense);
    int is_crit = (player->crit_chance > 0 && roll_percent() < player->crit_chance);
    if (is_crit) dmg *= 2;

    e->hp -= dmg;
    if (dmg > player->stats.max_damage_dealt) player->stats.max_damage_dealt = dmg;
    char ev[ENTITY_MAX_EVENTS_LEN];
    sprintf(ev, "Вы нанесли %d урона%s. ", dmg, is_crit ? " (КРИТ!)" : "");
    strcat(last_event, ev);

    if (e->hp <= 0) {
        e->is_alive = 0;
        cells[e->y][e->x] = FLOOR;
        if (e->type == ENT_TREE || e->type == ENT_ROCK) {
            (*res_destroyed)++;
            if (e->type == ENT_TREE) player->stats.trees_cut++;
            else player->stats.stones_mined++;
            int placed = 0;
            for (int i = 0; i < INVENTORY_SIZE; i++) {
                if (player->inventory[i] == 0) {
                    player->inventory[i] = e->drop_item_id;
                    sprintf(ev, "Объект разрушен! Получено: %s.", item_names[e->drop_item_id]);
                    strcat(last_event, ev);
                    placed = 1;
                    break;
                }
            }
            if (!placed) strcat(last_event, "Рюкзак полон!");
        } else if (e->type == ENT_MONSTER) {
            (*monsters_killed)++;
            player->stats.monsters_killed++;
            player->gold += e->gold_reward;
            sprintf(ev, "Монстр повержен! +%d золота.", e->gold_reward);
            strcat(last_event, ev);
        }
    } else if (e->type == ENT_MONSTER) {
        int mdmg = calc_damage(e->attack, player->defense);
        int mcrit = (e->crit_chance > 0 && roll_percent() < e->crit_chance);
        if (mcrit) mdmg *= 2;
        player->hp -= mdmg;
        if (mdmg > player->stats.max_damage_taken) player->stats.max_damage_taken = mdmg;
        sprintf(ev, "Монстр бьёт на %d%s.", mdmg, mcrit ? " (КРИТ!)" : "");
        strcat(last_event, ev);
    }
}

void write_adventure_report(const char *player_name, int day, int floor,
                            int res_destroyed, int monsters_killed) {
    FILE *f = fopen("diary.txt", "a");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть diary.txt для отчёта!\n");
        return;
    }
    fprintf(f, "=== Поход: %s, День %d, Этаж %d ===\n", player_name, day, floor);
    fprintf(f, "Добыто ресурсов: %d, Побеждено монстров: %d\n\n",
            res_destroyed, monsters_killed);
    fclose(f);
    printf("Отчёт о походе записан в diary.txt.\n");
}