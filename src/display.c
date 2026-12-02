// display.c - showing the game in the console: the board, scores, whose turn it is, messages.
// In the future it can be extended to a graphical version.
// It only SHOWS the game - it does not change anything (the board is changed in board.c).

#include <stdio.h>    // printf
#include <stdlib.h>   // system (clearing the terminal)
#include "board.h"
#include "display.h"

//defining colours
#define GREEN	"\033[32m"
#define RED		"\033[31m"
#define BLUE	"\033[34m"
#define ICE		"\033[46m"
#define CYAN	"\033[96m"
#define YELLOW	"\033[33m"
#define GRAY	"\033[90m"
#define WHITE	"\033[97m"
#define MAGENTA	"\033[35m"
#define RESET	"\033[0m"

//colour of each player's penguin, index = player number (index 0 is not used, players are 1..9)
static const char *player_colors[] = {WHITE, GREEN, RED, MAGENTA, BLUE, YELLOW, WHITE, GRAY, GREEN, RED};


//function clearing terminal, uses stdlib (system command)
void clear_screen(void){
	#ifdef _WIN32
		system("cls");
	#else
		system("clear");
	#endif
	return;
}


void display_board(const Board *board){
	//
	//--------------prints map and coordinates-----------------
	//
		printf("%s%35.35s< 0>", CYAN,"");
		for (int i = 0; i<board->cols;i++){	//column numbers (counted from 1)
				printf("<%2d>", i+1);
		}
		printf("%s\n",RESET);
		for (int i = 0; i<board->rows; i++){
			printf("%s%s%40s<%2d>", "",RESET,CYAN, i+1);	//row number (counted from 1)
			for (int j = 0; j<board->cols;j++){
				int fish = board_get_fish(board, i, j);
				int player = board_get_player(board, i, j);

				if (player != 0){	//penguin: "P<number>" in the player's colour
					printf("%s%s P%d ",ICE,player_colors[player],player);
				}
				else if (fish > 0){	//ice floe with fish
					printf("%s%s %d  ",ICE,WHITE,fish);
				}
				else{	//no ice floe ("00") = water
					printf("%s    ",RESET);
				}
			}
			printf("%s\n",RESET);
		}
		return;
}


void display_info(void){
/*
//	|----------LeaderBoard----------|-------Whos Turn is it---------|-----------All time Highscore----------|
//	|	540p	Player One			|		>>> Player Two <<<		|			1567p	67%covered			|
//	|	230p	Player Two			|--------------Phase------------|			1987p	57%covered			|
//	|	132p	Player Three		|		> Moving Penguins <		|			1109p	56%covered			|
//	|-------------------------------|-------------------------------|---------------------------------------|
//							< 0 > < 1 > < 2 > < 3 > < 4 > < 5 > < 6 > < 7 > < 8 > < 9 >
//							< 1 >   0     0     0     0     0     0     0     0     0
//							< 2 >   0     0     0     0     0     0     0     0     0
//							< 3 >   0     0     0     0     0     0     0     0     0
//							< 4 >   0     0     0     0     0     0     0     0     0
//							< 5 >   0     0     0     0     0     0     0     0     0
//							< 6 >   0     0     0     0     0     0     0     0     0
//							< 7 >   0     0     0     0     0     0     0     0     0
//							< 8 >   0     0     0     0     0     0     0     0     0
//							< 9 >   0     0     0     0     0     0     0     0     0


printf("|%s|, "Player One") --> |Player One|

printf("|%20s|, "Player One") --> |              Player One|
%20s 20 means > minimum 20 symbols from left

printf("|%-20s|, "Player One") --> |Player One              |
%20s 20 means > minimum 20 symbols from right

printf("|%-10.10s|, "Player One") --> |Player One              |
%-10.10s means > minum 10 symbols from right, maximum 10

*/

//example data - will be replaced with the real players when player.h is ready
char Player_One[] = "\033[32mPlayer One";
char Player_Two[] = "\033[31mPlayer Two";
char Player_Three[] = "\033[35mPlayer Three";


char *Player_Score_First = Player_One;
char *Player_Score_Second = Player_Two;
char *Player_Score_Third = Player_Three;

char Player_Turn[] = "Player One";

char All_Time_First[] = "1543 78p";
char All_Time_Second[] = "1893 69p";
char All_Time_Third[] = "1193 51p";

char Phase_name[]="Moving Penguins";
	printf("\t%s|----------%sLeaderBoard%s----------|-------%sWhos Turn is it%s---------|-----%sAll time Highscore%s--------|\n",GRAY,YELLOW,GRAY,YELLOW,GRAY,YELLOW,GRAY);
	printf("\t%s|     %s1. %-28.28s%s|        %s%-23.23s%s|        %s%-23.23s%s|\n", GRAY,WHITE,Player_Score_First,GRAY, WHITE, Player_Turn,GRAY, WHITE,All_Time_First,GRAY);
	printf("\t%s|     %s2. %-28.28s%s|------------%sPhase%s--------------|        %s%-23.23s%s|\n",GRAY,WHITE,Player_Score_Second,GRAY,YELLOW,GRAY,WHITE, All_Time_Second,GRAY);
	printf("\t%s|     %s3. %-28.28s%s|        %s%-23.23s%s|        %s%-23.23s%s|\n", GRAY,WHITE,Player_Score_Third,GRAY,WHITE, Phase_name,GRAY,WHITE,All_Time_Third,GRAY);
	printf("\t|-------------------------------|-------------------------------|-------------------------------|%s\n",RESET);

	return;
}
