#ifndef RULES_H
#define RULES_H

// rules.h - declarations of the rules module (see rules.c).
// Only "is it allowed?" questions: checks if placing a penguin or moving from A to B is legal
// (straight line, no holes, no jumping over penguins), if a penguin/player has any move left,
// and if the game is over.
// Does NOT change anything on the board - it only returns 1 (true) or 0 (false).

#include "board.h"

// Purpose: Checks if it is allowed to place a penguin on the specified field.
//          A field is valid if it is inside the board, has 1 fish, and has no penguin on it.
// Arguments: board - pointer to the game board (read-only), row - target row index, col - target column index.
// Result: Returns 1 if placement is legal, 0 otherwise.
int can_place_penguin(const Board *board, int row, int col);

// Purpose: Checks if moving a penguin from field A to field B is legal
//          (straight line: up/down/left/right, no holes, no jumping over penguins).
// Arguments: board - pointer to the game board (read-only),
//            from_row, from_col - starting coordinates (A),
//            to_row, to_col - destination coordinates (B).
// Result: Returns 1 if the move is allowed, 0 otherwise.
int can_move_penguin(const Board *board, int from_row, int from_col, int to_row, int to_col);

// Purpose: Checks if a specific penguin has at least one valid move in any direction.
// Arguments: board - pointer to the game board (read-only), row, col - current coordinates of the penguin.
// Result: Returns 1 if at least one move is possible, 0 otherwise.
int penguin_has_move(const Board *board, int row, int col);

// Purpose: Checks if a given player has any valid move left with any of their penguins.
// Arguments: board - pointer to the game board (read-only), player_id - ID of the player being checked.
// Result: Returns 1 if the player can make a move, 0 otherwise.
int player_has_move(const Board *board, int player_id);

// Purpose: Checks if the game has ended (no player has any legal moves left).
// Arguments: board - pointer to the game board (read-only).
// Result: Returns 1 if the game is over, 0 otherwise.
int is_game_over(const Board *board);

#endif
