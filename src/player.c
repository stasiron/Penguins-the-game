
// player.c - implementation of the player module (see player.h).
// Handles creating players from game settings, updating their score,
// tracking how many penguins they still need to place, and freeing memory.


#include <stdlib.h>   // malloc, free
#include <string.h>   // strncpy
#include "player.h"


void player_init(Player *player, int id, const char *name, int penguins)
{
    if (player == NULL)
        return;

    player->id = id;

    // Copy the player's name safely (at most MAX_NAME_LEN characters + '\0' at the end)
    if (name != NULL)
    {
        strncpy(player->name, name, MAX_NAME_LEN);
        player->name[MAX_NAME_LEN] = '\0';
    }
    else
    {
        player->name[0] = '\0';
    }

    player->score = 0;
    player->penguins_to_place = penguins;
}

Player *players_create(const Settings *settings)
{
    if (settings == NULL || settings->num_players <= 0)
        return NULL;

    // Allocate memory for an array of num_players Player structs
    Player *players = malloc((size_t)settings->num_players * sizeof(Player));
    if (players == NULL)
        return NULL;

    // Fill each player using the data read in input.c
    for (int i = 0; i < settings->num_players; i++)
    {
        player_init(&players[i], i + 1, settings->names[i], settings->num_penguins);
    }

    return players;
}

void players_free(Player *players)
{
    // free(NULL) is safe in C, so no extra check is needed
    free(players);
}

void player_add_points(Player *player, int points)
{
    if (player == NULL)
        return;

    player->score += points;
}

void player_use_penguin(Player *player)
{
    if (player == NULL)
        return;

    if (player->penguins_to_place > 0)
    {
        player->penguins_to_place--;
    }
}
