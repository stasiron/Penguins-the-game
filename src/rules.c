// rules.c - implementation of the game rules (see rules.h).
// Every function only reads the board (const Board *) and returns 1 (allowed/true) or 0 (not allowed/false).

#include <stddef.h>   // NULL
#include "rules.h"

int can_place_penguin(const Board *board, int row, int col)
{
    if (board == NULL)
        return 0;

    // 1. Field must be inside the board
    if (!board_is_inside(board, row, col))
        return 0;

    // 2. Field must have no penguin on it
    if (board_get_player(board, row, col) != 0)
        return 0;

    // 3. In Penguins, you can only place a penguin on an ice floe with 1 fish
    if (board_get_fish(board, row, col) != 1)
        return 0;

    return 1;
}

int can_move_penguin(const Board *board, int from_row, int from_col, int to_row, int to_col)
{
    if (board == NULL)
        return 0;

    // Both fields must be inside the board
    if (!board_is_inside(board, from_row, from_col) || !board_is_inside(board, to_row, to_col))
        return 0;

    // There must be a penguin on the starting field
    if (board_get_player(board, from_row, from_col) == 0)
        return 0;

    // Cannot "move" to the same field
    if (from_row == to_row && from_col == to_col)
        return 0;

    // Must move in a straight line (same row OR same column)
    if (from_row != to_row && from_col != to_col)
        return 0;

    // Determine step direction: -1, 0, or +1 for row and column
    int step_row = 0;
    int step_col = 0;

    if (to_row > from_row)
        step_row = 1;
    else if (to_row < from_row)
        step_row = -1;

    if (to_col > from_col)
        step_col = 1;
    else if (to_col < from_col)
        step_col = -1;

    // Walk step by step from the next field up to the destination field
    int r = from_row + step_row;
    int c = from_col + step_col;

    while (1)
    {
        // Cannot enter water/hole (0 fish) or another penguin
        if (board_get_fish(board, r, c) <= 0)
            return 0;
        if (board_get_player(board, r, c) != 0)
            return 0;

        // Reached the destination and every field on the way was clear
        if (r == to_row && c == to_col)
            return 1;

        r += step_row;
        c += step_col;
    }
}

int penguin_has_move(const Board *board, int row, int col)
{
    if (board == NULL)
        return 0;

    // A penguin can move if it can take at least 1 step up, down, left, or right
    if (can_move_penguin(board, row, col, row - 1, col)) return 1; // up
    if (can_move_penguin(board, row, col, row + 1, col)) return 1; // down
    if (can_move_penguin(board, row, col, row, col - 1)) return 1; // left
    if (can_move_penguin(board, row, col, row, col + 1)) return 1; // right

    return 0;
}

int player_has_move(const Board *board, int player_id)
{
    if (board == NULL || player_id <= 0)
        return 0;

    // Check every field on the board; if it has this player's penguin and it can move, return 1
    for (int r = 0; r < board->rows; r++)
    {
        for (int c = 0; c < board->cols; c++)
        {
            if (board_get_player(board, r, c) == player_id && penguin_has_move(board, r, c))
                return 1;
        }
    }

    return 0;
}

int is_game_over(const Board *board)
{
    if (board == NULL)
        return 1;

    // If any penguin on the board can still move, the game is NOT over
    for (int r = 0; r < board->rows; r++)
    {
        for (int c = 0; c < board->cols; c++)
        {
            if (board_get_player(board, r, c) != 0 && penguin_has_move(board, r, c))
                return 0;
        }
    }

    // No penguin can move -> game over
    return 1;
}
