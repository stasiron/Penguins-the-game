// input.c - getting decisions from the human player:
// game settings and field coordinates from the keyboard 
// and checking that the input has a sensible FORMAT (a number where a number is expected, a correct letter).
// It does NOT check the game rules - that is done in rules.c

#include <stdio.h> 
#include <string.h>   // strcmp - comparing player names
#include "input.h"    // Settings, MAX_NAME_LEN and declarations of the functions below
static int max_int(int a, int b)
{
    return (a > b) ? a : b; 
}

// Throws away the rest of the current line (e.g. "abc" after a wrong answer),
// so that the next scanf starts from a clean line.
void clear_input_buffer(void)
{
    int c;   // int, not char, because EOF (-1) must also fit
    while ((c = getchar()) != '\n' && c != EOF);   // read characters until Enter or the end of input
}

// Checks every pair of names (i, j) with j > i, so no pair is compared twice.
int all_names_different(char names[][MAX_NAME_LEN + 1], int count)
{
    for (int i = 0; i < count; i++)
        for (int j = i + 1; j < count; j++)
            if (strcmp(names[i], names[j]) == 0)   // strcmp returns 0 when the texts are equal
                return 0;  
    return 1;               // all names are different
}

// Asks for all names; if two are the same, asks for ALL of them again.
void read_player_names(char names[][MAX_NAME_LEN + 1], int count)
{
    int ok = 0;   // 1 = all names are different
    do
    {
        for (int i = 0; i < count; i++)
        {
            printf("Enter the name of player %d (max %d characters): ", i + 1, MAX_NAME_LEN);
            scanf("%10s", names[i]);   // %10s = at most 10 characters, so the array (11 with '\0') cannot overflow
            clear_input_buffer();      // drop the rest of the line (e.g. a too long name)
        }
        ok = all_names_different(names, count);
        if (!ok)
            printf("All player names must be different. Please enter them again.\n");
    } while (!ok);   
}

// The whole menu before the game. Fills the struct under the address "settings".
// Returns 1 = start the game, 0 = quit.
int read_settings(Settings *settings)
{
    int max_map_size = 100;   // maximum number of rows / columns
    int min_map_size = 0;     // minimum map size based on number of penguins and players
    char ans = 0;             // answer to the "play against the Bot?" question
    char begin = 0;           // B - begin the game, Q - quit, E - edit settings

    // start with everything set to 0
    settings->mode = 0;       // 0 - not selected, 1 - against the Bot, 2 - against other players
    settings->num_players = 0;
    settings->num_penguins = 0;
    settings->rows = 0;
    settings->cols = 0;

    // the whole menu repeats until the user types B (E = go round again and change the settings)
    while (begin != 'B' && begin != 'b')
    {
        // 1) game mode: Bot or other players
        printf("Do you want to play against the Bot?\n");
        printf("Enter Y for Yes, N for No: ");
        scanf(" %c", &ans);      // the space before %c skips Enter left from earlier input
        clear_input_buffer();
        while (ans != 'Y' && ans != 'y' && ans != 'N' && ans != 'n')   // ask until Y or N
        {
            printf("Invalid input. Please enter Y or N: ");
            scanf(" %c", &ans);
            clear_input_buffer();
        }
        if (ans == 'Y' || ans == 'y')
        {
            settings->mode = 1;
            printf("Bot not available.\n");   // the Bot is not written yet -> end the program
            return 0;
        }
        settings->mode = 2;
        printf("You chose to play against other players.\n");

        // 2) number of players 2..4; scanf != 1 means the user did not type a number
        printf("Enter the number of players between 2 and 4: ");
        while (scanf("%d", &settings->num_players) != 1 || settings->num_players < 2 || settings->num_players > 4)
        {
            clear_input_buffer();
            printf("Invalid number of players. Please enter a number between 2 and 4: ");
        }
        clear_input_buffer();
        printf("You chose %d players.\n", settings->num_players);

        // 3) number of penguins per player 1..4
        printf("Enter the number of penguins between 1 and 4: ");
        while (scanf("%d", &settings->num_penguins) != 1 || settings->num_penguins < 1 || settings->num_penguins > 4)
        {
            clear_input_buffer();
            printf("Invalid number of penguins. Please enter a number between 1 and 4: ");
        }
        clear_input_buffer();
        printf("You chose %d penguins.\n", settings->num_penguins);

        // 4) map size: the board must be big enough for all penguins
        min_map_size = max_int(settings->num_penguins, settings->num_players) * 2 + 2;
        printf("Enter the number of rows (n) for the map between %d and %d: ", min_map_size, max_map_size);
        while (scanf("%d", &settings->rows) != 1 || settings->rows < min_map_size || settings->rows > max_map_size)
        {
            clear_input_buffer();
            printf("Invalid map size. n must be between %d and %d. Please enter it again: ", min_map_size, max_map_size);
        }
        clear_input_buffer();
        printf("Enter the number of columns (m) for the map between %d and %d: ", min_map_size, max_map_size);
        while (scanf("%d", &settings->cols) != 1 || settings->cols < min_map_size || settings->cols > max_map_size)
        {
            clear_input_buffer();
            printf("Invalid map size. m must be between %d and %d. Please enter it again: ", min_map_size, max_map_size);
        }
        clear_input_buffer();
        printf("You chose a map size of %d rows and %d columns.\n", settings->rows, settings->cols);

        // 5) summary and the final choice: B - begin, Q - quit, E - edit (the loop runs again)
        printf("chosen game mode: %d\n", settings->mode);
        printf("number of players: %d\n", settings->num_players);
        printf("number of penguins: %d\n", settings->num_penguins);
        printf("map size: %d rows, %d columns\n", settings->rows, settings->cols);
        printf("Type B to begin the game, Q to quit and E to edit settings.\n");
        scanf(" %c", &begin);
        clear_input_buffer();
        while (begin != 'B' && begin != 'b' && begin != 'Q' && begin != 'q' && begin != 'E' && begin != 'e')
        {
            printf("Invalid input. Type B to begin the game, Q to quit and E to edit settings: \n");
            scanf(" %c", &begin);
            clear_input_buffer();
        }
        if (begin == 'Q' || begin == 'q')
        {
            printf("Quitting the game...\n");
            return 0;
        }
    }

    read_player_names(settings->names, settings->num_players);
    printf("Starting the game...\n");

    return 1;
}

// Shows "prompt" and asks until the user types a whole number from min to max.
// Used for the row and the column (later also for the menu numbers).
int read_int_in_range(const char *prompt, int min, int max)
{
    int value;   // the number typed by the player

    printf("%s", prompt);   // e.g. "Row: "
    // repeat while: it is not a number (scanf != 1) OR it is too small OR too big
    while (scanf("%d", &value) != 1 || value < min || value > max)
    {
        if (feof(stdin))     // the input has ended (EOF) - stop asking, otherwise endless loop
            return min;
        clear_input_buffer();   // throw away the wrong text, e.g. "abc"
        printf("Please enter a number from %d to %d: ", min, max);
    }
    clear_input_buffer();   // throw away the rest of the line (Enter)
    return value;           // always a number from min to max
}

// Reads one field of the board: row and column.
// Returns TWO numbers through pointers (return can give back only one).
int read_coordinates(int *row, int *col)
{
    // the player counts from 1, the program from 0 -> "- 1"
    // 100 = the biggest possible board; whether the field is on THIS board is checked by rules.c
    *row = read_int_in_range("Row: ", 1, 100) - 1;      // write the row under the address "row"
    *col = read_int_in_range("Column: ", 1, 100) - 1;   // write the column under the address "col"
    if (feof(stdin))   // the input has ended - tell game.c to stop the game
        return 0;
    return 1;          // coordinates were read correctly
}
