// main.c - starting point of the program: the "table of contents" of the game.
// It does not contain the game logic itself, it only calls the modules in the right order:
// settings (input.c) -> start (game.c) -> placement -> movement -> results -> cleanup.

#include <stdio.h>     // printf
#include "input.h"     // Settings, read_settings
#include "game.h"      // GameState, game_init, run_placement_phase, run_movement_phase, game_free
#include "player.h"    // full Player struct (name, score) - needed to print the results
#include "display.h"   // clear_screen, display_board

int main(void)
{
    Settings settings;   // settings chosen in the menu (players, penguins, board size, names)
    GameState game;      // whole state of the game: board, players, phase, whose turn

    // show the menu and fill settings; 0 = the user chose to quit
    if (!read_settings(&settings))
        return 0;

    // create the board and the players from the settings; 0 = not enough memory
    if (!game_init(&game, &settings))
    {
        printf("Not enough memory.\n");
        return 1;   // 1 = the program ended with an error
    }

    clear_screen();              // clear the console after the menu
    display_board(game.board);   // show the starting board with fish

    run_placement_phase(&game);  // phase 1: players place their penguins in turns
    run_movement_phase(&game);   // phase 2: players move until nobody can move

    // results: name and score of every player
    printf("Game over!\n");
    for (int i = 0; i < game.num_players; i++)
        printf("%s: %d point(s)\n", game.players[i].name, game.players[i].score);

    game_free(&game);   // free the memory of the board and the players
    return 0;           // 0 = the program ended correctly
}

// build:  gcc -Wall src/*.c -o penguins.exe
// run:    .\penguins.exe