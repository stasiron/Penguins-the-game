#ifndef PLAYER_H
#define PLAYER_H

#include "input.h"
typedef struct Player {
    int id;
    char name[MAX_NAME_LEN + 1];
    int score;
    int penguins_to_place;
} Player;

void player_init(Player *player, int id, const char *name, int penguins);

Player *players_create(const Settings *settings);

void players_free(Player *players);

void player_add_points(Player *player, int points);

void player_use_penguin(Player *player);
#endif