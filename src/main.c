#include <stdio.h>
#include "input.h"
#include "board.h"
#include "display.h"

int main(void)
{
    Settings settings;

    if (!read_settings(&settings))
        return 0;

    Board *board = board_create(settings.rows, settings.cols);
    if (board == NULL)
    {
        printf("Not enough memory.\n");
        return 1;
    }
    board_fill_random(board);

    clear_screen();
    display_board(board);

    board_free(board);
    return 0;
}