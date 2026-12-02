#include <stdlib.h>
#include <time.h>
#include "board.h"
//static - function only in thios file
static int random_int(int up_to); // random number from 0..up_to-1
static void generate_ice(Board *board);

static int random_int(int up_to){
	if (up_to<=0) return 0;
	return rand() % (up_to);
}

static void generate_ice(Board *board){
    int rows = board->rows;
    
	int cols = board->cols;

	// parametres for ice floe generator
		int Corner=0; //selecred Corner
		int x = 0; // position of x change
		int y = 0; // position of y change
		int xi = 0; // if tile is occupied it will change by this variable and try again
		int yi = 0;
		//im generating a static ice floes = the map_size (or bigger it can change)
		//for (int i = 0;i<map_size;i++){
		for (int i = 0;i<rows*cols*65/100;i++){ //65 is a % of ice
		
			Corner = random_int(4); //im randomising witch Corner i will change
			if (Corner == 0 || Corner == 2){ //this if statemant sets corrects variable for each tile
				x = 0;	//coordinate variable
				xi=1;	//change if neseseraly
				if (Corner == 0){
					y = 0;
					yi=1;
				}
				else{
					y = cols-1;
					yi=-1;
				}
			}
			else{
				x = rows-1;
				xi=-1;
				if (Corner == 1){
					y = 0;
					yi=1;
				}
				else{
					y = cols-1;
					yi=-1;
				}
			}
			//
			//	0(0,0)1,1			1(map_size,0)-1,1
			//
			//	2(0,map_size)1,-1	3(map_size,map_size)-1,-1
			//

			icefloe:

			if (board_is_inside(board, x, y) && board->fields[x][y].fish==-1){
				int temp =random_int(2);
				if (temp == 0){
						x+=xi;
				}
				else{
					y+=yi;
				}
				goto icefloe;
			}
            if (!board_is_inside(board, x, y)) continue;   // walked off the board - skip this try
			//printf("Corner %d\t x:%d, y:%d\t", Corner,x,y);

			island:
			if (Corner == 0){
				if (x>0){ //left
					if (board->fields[x-1][y].fish == 0){
						x-=1;
						goto island;
					}
				}
				if (y>0){ //top
					if (board->fields[x][y-1].fish == 0){
						y-=1;
						goto island;
					}
				}
			}
			else if (Corner == 1){
				if (x<rows-1){//right
					if (board->fields[x+1][y].fish == 0){
						x+=1;
						goto island;
					}
				}
				if (y>0){ //top
					if (board->fields[x][y-1].fish == 0){
						y-=1;
						goto island;
					}
				}
			}
			else if (Corner == 2){
				if (x>0){ //left
					if (board->fields[x-1][y].fish == 0){
						x-=1;
						goto island;
					}
				}
				if (y<cols-1){ //bottom
					if (board->fields[x][y+1].fish == 0){
						y+=1;
						goto island;
					}
				}
			}
			else{
				if (x<rows-1){//right
					if (board->fields[x+1][y].fish == 0){
						x+=1;
						goto island;
					}
				}
				if (y<cols-1){ //bottom
					if (board->fields[x][y+1].fish == 0){
						y+=1;
						goto island;
					}
				}
			}
			board->fields[x][y].fish = -1;
		}
	//
		int temp = 0;
		int add_r = rows/2;   // half of the rows
		int add_c = cols/2;   // half of the columns
		for (int i=0;i<add_r;i++){
			for (int j=0;j<cols;j++){
				temp=board->fields[i][j].fish;
				board->fields[i][j].fish=board->fields[i+add_r][j].fish;
				board->fields[i+add_r][j].fish=temp;
			}
		}//*/
        for (int i=0;i<rows;i++){
            for (int j=0;j<add_c;j++){
				temp=board->fields[i][j].fish;
				board->fields[i][j].fish=board->fields[i][j+add_c].fish;
				board->fields[i][j+add_c].fish=temp;
			}
		}//*/
	return;
}