#include <stdio.h>
#include "board.h"
#include "player.h"
#include "game.h"

int game_init(GameState *game, const Settings *settings)
{
    game->board = board_create(settings->rows, settings->cols);
    if (game->board == NULL)
        return 0;
    board_fill_random(game->board);

    game->players = players_create(settings);
    if (game->players == NULL)
    {
        board_free(game->board);
        return 0;
    }

    game->num_players = settings->num_players;
    game->penguins_per_player = settings->num_penguins;
    game->phase = PHASE_PLACEMENT;
    game->current_player = 0;
    return 1;
}

void game_free(GameState *game)
{
    board_free(game->board);
    players_free(game->players);
    game->board = NULL;
    game->players = NULL;
}
#include "rules.h"

int place_penguin(GameState *game, int row, int col)
{
    Player *player = &game->players[game->current_player];

    if (!can_place_penguin(game->board, row, col))
        return 0;

    board_set_player(game->board, row, col, player->id);
    player_add_points(player, board_take_fish(game->board, row, col));
    player_use_penguin(player);
    return 1;
}
#include "display.h"

void next_player(GameState *game)
{
    game->current_player = (game->current_player + 1) % game->num_players;
}

void run_placement_phase(GameState *game)
{
    int total = game->num_players * game->penguins_per_player;
    int placed = 0;

    clear_screen();
    display_board(game->board);

    while (placed < total)
    {
        Player *player = &game->players[game->current_player];
        int row, col;

        printf("%s (P%d), place your penguin (%d left).\n",
               player->name, player->id, player->penguins_to_place);

        if (!read_coordinates(&row, &col))
            return;

        if (place_penguin(game, row, col))
        {
            placed++;
            next_player(game);
            clear_screen();
            display_board(game->board);
        }
        else
            printf("You can't place a penguin there. Choose a free field with exactly 1 fish.\n");
    }

    game->phase = PHASE_MOVEMENT;
}
int make_move(GameState *game, int from_row, int from_col, int to_row, int to_col)
{
    Player *player = &game->players[game->current_player];

    if (board_get_player(game->board, from_row, from_col) != player->id)
        return 0;
    if (!can_move_penguin(game->board, from_row, from_col, to_row, to_col))
        return 0;

    player_add_points(player, board_take_fish(game->board, to_row, to_col));
    board_set_player(game->board, to_row, to_col, player->id);
    board_remove_floe(game->board, from_row, from_col);
    return 1;
}

void run_movement_phase(GameState *game)
{
    while (!is_game_over(game->board))
    {
        Player *player = &game->players[game->current_player];
        int from_row, from_col, to_row, to_col;

        if (!player_has_move(game->board, player->id))
        {
            printf("%s (P%d) cannot move - turn skipped.\n", player->name, player->id);
            next_player(game);
            continue;
        }

        printf("%s (P%d), move a penguin. Score: %d\n", player->name, player->id, player->score);
        printf("From - ");
        if (!read_coordinates(&from_row, &from_col))
            return;
        printf("To - ");
        if (!read_coordinates(&to_row, &to_col))
            return;

        if (make_move(game, from_row, from_col, to_row, to_col))
        {
            next_player(game);
            clear_screen();
            display_board(game->board);
        }
        else
            printf("You can't make this move. Move your own penguin in a straight line over ice.\n");
    }

    game->phase = PHASE_GAME_OVER;
}
