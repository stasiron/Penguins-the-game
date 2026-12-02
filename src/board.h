#ifndef BOARD_H
#define BOARD_H

typedef struct {
    int fish;   //amount of fishes on the tail (0,1,2,3)
    int player; //which player is on the tail? (0 - none, 1..3)
}Field;

typedef struct Board{
    int rows; //rows and columds  of the map
    int cols; //columns and columds  of the map
    Field **fields;
}Board;

Board *board_create(int rows, int cols);
void board_fill_random(Board *board); //fills board withrandom number of fishes, (for now random, later we will force to palce 1 fish * amount_of_players * amount_of_penguins)
void board_free(Board *board); // frees memory -> to do
int board_is_inside(const Board *board, int row, int col); // return 1 if a tile is inside a board, 0 if not
int board_get_fish(const Board *board, int row, int col); //return amount of fishes
int board_get_player(const Board *board, int row, int col); //rerturn player ID
void board_set_player(Board *board, int row, int col, int player); //sets a player on a tile (should it be here on in a player.h?)
int board_take_fish(Board *board, int row, int col); // gets fishes from a tile, (should it be here on in a player.h?)
void board_remove_floe(Board *board, int row, int col); //removes floe after a move, makes a tile 00

#endif