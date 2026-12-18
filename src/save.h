#ifndef SAVE_H
#define SAVE_H

#include "player.h"

int save_player(Player *player, int day, int hour, const char *filename);
int load_player(Player **player, int *day, int *hour, const char *filename);

#endif