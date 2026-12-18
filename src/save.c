#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "save.h"

int save_player(Player *player, int day, int hour, const char *filename) {
    if (player == NULL) {
        printf("Сначала создайте персонажа!\n");
        return 0;
    }
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл %s для записи!\n", filename);
        return 0;
    }

    fprintf(f, "%s\n", player->name);
    fprintf(f, "%d %d %d %d\n", player->hp, player->max_hp, player->stamina, player->max_stamina);
    fprintf(f, "%d\n", player->gold);
    fprintf(f, "%d %d %d %d\n", player->attack, player->defense, player->crit_chance, player->dodge_chance);
    fprintf(f, "%d %d\n", player->x, player->y);
    fprintf(f, "%d %d\n", day, hour);

    for (int i = 0; i < INVENTORY_SIZE; i++) fprintf(f, "%d ", player->inventory[i]);
    fprintf(f, "\n");

    for (int i = 0; i < EQUIP_SLOTS; i++) {
        fprintf(f, "%s %d %d %d %d\n",
                player->equipment[i].name[0] ? player->equipment[i].name : "-",
                (int)player->equipment[i].slot,
                player->equipment[i].bonus_hp,
                player->equipment[i].bonus_stamina,
                player->equipment[i].is_equipped);
    }

    fprintf(f, "%d %d %d %d %d %d %d %d %d %d\n",
            player->stats.total_steps, player->stats.trees_cut,
            player->stats.stones_mined, player->stats.medkits_collected,
            player->stats.monsters_killed, player->stats.max_floor,
            player->stats.max_damage_dealt, player->stats.max_damage_taken,
            player->stats.min_floor_time_sec, player->stats.total_play_time_sec);

    fprintf(f, "%ld\n", (long)time(NULL));

    fclose(f);
    printf("Персонаж сохранён в %s.\n", filename);
    return 1;
}

int load_player(Player **player, int *day, int *hour, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Ошибка: файл сохранения %s не найден!\n", filename);
        return 0;
    }

    Player *p = malloc(sizeof(Player));
    if (p == NULL) {
        printf("Ошибка: не удалось выделить память!\n");
        fclose(f);
        return 0;
    }

    if (fscanf(f, "%31s", p->name) != 1 ||
        fscanf(f, "%d %d %d %d", &p->hp, &p->max_hp, &p->stamina, &p->max_stamina) != 4 ||
        fscanf(f, "%d", &p->gold) != 1 ||
        fscanf(f, "%d %d %d %d", &p->attack, &p->defense, &p->crit_chance, &p->dodge_chance) != 4 ||
        fscanf(f, "%d %d", &p->x, &p->y) != 2 ||
        fscanf(f, "%d %d", day, hour) != 2) {
        printf("Ошибка: файл сохранения повреждён!\n");
        free(p);
        fclose(f);
        return 0;
    }

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (fscanf(f, "%d", &p->inventory[i]) != 1) {
            printf("Ошибка: файл сохранения повреждён!\n");
            free(p);
            fclose(f);
            return 0;
        }
    }

    for (int i = 0; i < EQUIP_SLOTS; i++) {
        int slot;
        if (fscanf(f, "%31s %d %d %d %d", p->equipment[i].name, &slot,
                   &p->equipment[i].bonus_hp, &p->equipment[i].bonus_stamina,
                   &p->equipment[i].is_equipped) != 5) {
            printf("Ошибка: файл сохранения повреждён!\n");
            free(p);
            fclose(f);
            return 0;
        }
        if (strcmp(p->equipment[i].name, "-") == 0) p->equipment[i].name[0] = '\0';
        p->equipment[i].slot = (EquipSlot)slot;
    }

    if (fscanf(f, "%d %d %d %d %d %d %d %d %d %d",
               &p->stats.total_steps, &p->stats.trees_cut,
               &p->stats.stones_mined, &p->stats.medkits_collected,
               &p->stats.monsters_killed, &p->stats.max_floor,
               &p->stats.max_damage_dealt, &p->stats.max_damage_taken,
               &p->stats.min_floor_time_sec, &p->stats.total_play_time_sec) != 10) {
        printf("Ошибка: файл сохранения повреждён!\n");
        free(p);
        fclose(f);
        return 0;
    }

    long saved_time = 0;
    if (fscanf(f, "%ld", &saved_time) == 1 && saved_time > 0) {
        long now = (long)time(NULL);
        long diff = now - saved_time;
        if (diff > 0) {
            long minutes = diff / 60;
            if (minutes > 1440) minutes = 1440;
            if (minutes > 0) {
                int income = (int)(minutes * 2);
                p->gold += income;
                printf("Вы отсутствовали %ld минут. Ваша ферма заработала %d золота!\n",
                       minutes, income);
            }
        }
    }

    fclose(f);
    if (*player != NULL) free_player(player);
    *player = p;
    printf("Персонаж %s загружен из %s.\n", p->name, filename);
    return 1;
}