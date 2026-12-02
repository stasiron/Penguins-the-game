#ifndef DISPLAY_H
#define DISPLAY_H

// display.h - declarations of the display module (see display.c and GitHub issue #6).
// The display module only SHOWS the game - it does not change anything.

#include "board.h"

// Purpose: Clears the console window.
// Arguments: none.
// Result: none.
void clear_screen(void);

// Purpose: Prints the board with column and row numbers (counted from 1):
//          ice floes with the number of fish, penguins as "P<number>" in the player's colour,
//          fields without an ice floe ("00") as water.
// Arguments: board - the board to print (read-only).
// Result: none.
void display_board(const Board *board);

// Purpose: Prints the info panel: leaderboard, whose turn it is, phase of the game.
//          For now it uses example data - it will use the real players when player.h is ready.
// Arguments: none.
// Result: none.
void display_info(void);

#endif
