#include <stdio.h>     
#include "game.h"      // GameState, Phase and declarations of the functions below
#include "board.h"     // full Board struct + board_create, board_set_player, board_take_fish, ...
#include "player.h"    // full Player struct + players_create, player_add_points, ...
#include "rules.h"     // can_place_penguin, can_move_penguin, player_has_move, is_game_over
#include "display.h"   // clear_screen, display_board

// Fills the game state from the settings: creates the board and the players.
// Returns 1 = OK, 0 = not enough memory.
int game_init(GameState *game, const Settings *settings)
{
    // "->" because game is an ADDRESS of the struct (in main it is "game.board" with a dot)
    game->board = board_create(settings->rows, settings->cols);   // memory for the board
    if (game->board == NULL)   // NULL = malloc failed
        return 0;
    board_fill_random(game->board);   // random fish 1..3 on the ice floes

    game->players = players_create(settings);   // array of players: names, id 1..N, score 0
    if (game->players == NULL)
    {
        board_free(game->board);   // the board was created - free it before leaving
        return 0;
    }

    game->num_players = settings->num_players;
    game->penguins_per_player = settings->num_penguins;
    game->phase = PHASE_PLACEMENT;   // the game starts with placing the penguins
    game->current_player = 0;        // index 0 = the first player starts
    return 1;
}

// Frees everything that game_init created (every create has its free).
void game_free(GameState *game)
{
    board_free(game->board);
    players_free(game->players);
    game->board = NULL;     // NULL = "nothing here", so nobody uses the freed memory by mistake
    game->players = NULL;
}

// Places a penguin of the current player on (row, col), indexes from 0.
// Returns 1 = placed, 0 = not allowed (the player has to choose again).
int place_penguin(GameState *game, int row, int col)
{
    // address of the current player -> changes go to the original player in the array
    Player *player = &game->players[game->current_player];

    if (!can_place_penguin(game->board, row, col))   // rules: inside the board, exactly 1 fish, no penguin
        return 0;

    board_set_player(game->board, row, col, player->id);                       // put the penguin on the field
    player_add_points(player, board_take_fish(game->board, row, col));         // take the fish (field -> 0) and add it to the score
    player_use_penguin(player);                                                // one penguin less to place
    return 1;
}

// Passes the turn to the next player: 0 -> 1 -> ... -> last -> 0 again.
void next_player(GameState *game)
{
    game->current_player = (game->current_player + 1) % game->num_players;   // % = remainder, wraps back to 0
}

// Phase 1: players place their penguins one by one until all penguins are on the board.
void run_placement_phase(GameState *game)
{
    int total = game->num_players * game->penguins_per_player;   // how many penguins in the whole game
    int placed = 0;                                              // how many are already on the board

    clear_screen();
    display_board(game->board);

    while (placed < total)
    {
        Player *player = &game->players[game->current_player];   // whose turn it is
        int row, col;                                            // the field chosen by the player

        printf("%s (P%d), place your penguin (%d left).\n",
               player->name, player->id, player->penguins_to_place);

        if (!read_coordinates(&row, &col))   // 0 = the input has ended -> stop the phase
            return;

        if (place_penguin(game, row, col))
        {
            placed++;              // one more penguin on the board
            next_player(game);     // only after a CORRECT placement the turn goes to the next player
            clear_screen();
            display_board(game->board);
        }
        else   // wrong field: no next_player, so the same player tries again
            printf("You can't place a penguin there. Choose a free field with exactly 1 fish.\n");
    }

    game->phase = PHASE_MOVEMENT;   // all penguins placed -> the movement phase can start
}

// Moves a penguin of the current player from (from_row, from_col) to (to_row, to_col).
// Returns 1 = moved, 0 = not allowed (the player has to choose again).
int make_move(GameState *game, int from_row, int from_col, int to_row, int to_col)
{
    Player *player = &game->players[game->current_player];

    // the starting field must have a penguin of THIS player (rules.c does not know whose turn it is)
    if (board_get_player(game->board, from_row, from_col) != player->id)
        return 0;
    // rules: straight line, only over ice, no jumping over water or other penguins
    if (!can_move_penguin(game->board, from_row, from_col, to_row, to_col))
        return 0;

    player_add_points(player, board_take_fish(game->board, to_row, to_col));   // take the fish from the target field
    board_set_player(game->board, to_row, to_col, player->id);                 // put the penguin on the target field
    board_remove_floe(game->board, from_row, from_col);                        // the field it left becomes water
    return 1;
}

// Phase 2: players move in turns until nobody can move.
void run_movement_phase(GameState *game)
{
    while (!is_game_over(game->board))   // the game goes on while at least one penguin can move
    {
        Player *player = &game->players[game->current_player];
        int from_row, from_col, to_row, to_col;   // where the penguin starts and where it goes

        if (!player_has_move(game->board, player->id))   // all penguins of this player are blocked
        {
            printf("%s (P%d) cannot move - turn skipped.\n", player->name, player->id);
            next_player(game);
            continue;   // skip the rest of the loop and go to the next player
        }

        printf("%s (P%d), move a penguin. Score: %d\n", player->name, player->id, player->score);
        printf("From - ");
        if (!read_coordinates(&from_row, &from_col))   // 0 = the input has ended -> stop
            return;
        printf("To - ");
        if (!read_coordinates(&to_row, &to_col))
            return;

        if (make_move(game, from_row, from_col, to_row, to_col))
        {
            next_player(game);   // correct move -> next player's turn
            clear_screen();
            display_board(game->board);
        }
        else   // wrong move: the same player tries again
            printf("You can't make this move. Move your own penguin in a straight line over ice.\n");
    }

    game->phase = PHASE_GAME_OVER;   // nobody can move -> the game is over
}
