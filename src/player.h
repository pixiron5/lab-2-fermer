#ifndef PLAYER_H
#define PLAYER_H

#include "utils.h"

typedef enum {
    SLOT_HEAD = 0,
    SLOT_BODY,
    SLOT_FEET
} EquipSlot;

typedef struct {
    char name[MAX_NAME_LEN];
    EquipSlot slot;
    int bonus_hp;
    int bonus_stamina;
    int is_equipped;
} Equipment;

typedef struct Stats {
    int total_steps;
    int trees_cut;
    int stones_mined;
    int medkits_collected;
    int monsters_killed;
    int max_floor;
    int max_damage_dealt;
    int max_damage_taken;
    int min_floor_time_sec;
    int total_play_time_sec;
} Stats;

typedef struct Player {
    char name[MAX_NAME_LEN];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int attack;
    int defense;
    int crit_chance;
    int dodge_chance;
    int x, y;
    int inventory[INVENTORY_SIZE];
    Equipment equipment[EQUIP_SLOTS];
    Stats stats;
} Player;

Player *create_player(void);
void free_player(Player **player);
void show_player(Player *player, char names[][MAX_NAME_LEN], int day, int hour);
void show_hud(Player *player, int floor, int hour);
void show_stats(Player *player);
void recalc_stats(Player *player);
void equipment_menu(Player *player);

void show_inventory(int inv[], char names[][MAX_NAME_LEN]);
void put_item(int inv[]);
void drop_item(int inv[], char names[][MAX_NAME_LEN]);
void find_favorite(int inv[], char names[][MAX_NAME_LEN]);
void find_by_name(int inv[], char names[][MAX_NAME_LEN]);

#endif