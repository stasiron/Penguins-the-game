#include <stdio.h>
#include "input.h"
#include "game.h"
#include "player.h"
#include "display.h"

int main(void)
{
    Settings settings;
    GameState game;

    if (!read_settings(&settings))
        return 0;

    if (!game_init(&game, &settings))
    {
        printf("Not enough memory.\n");
        return 1;
    }
    clear_screen();
    display_board(game.board);
        run_placement_phase(&game);

        run_movement_phase(&game);

    printf("Game over!\n");
    for (int i = 0; i < game.num_players; i++)
        printf("%s: %d point(s)\n", game.players[i].name, game.players[i].score); 

    game_free(&game);
    return 0;
}