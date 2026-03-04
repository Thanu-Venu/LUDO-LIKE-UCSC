#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<stdbool.h>
#include "types.h"
#include "gamelogic.h"


int player_start_positions[PLAYERS] = {
    START_POSITION_YELLOW, START_POSITION_BLUE, START_POSITION_RED, START_POSITION_GREEN
};

int player_approach_position[PLAYERS] = {
    approach_position_YELLOW, approach_position_BLUE, approach_position_RED, approach_position_GREEN
};


void printplayer(int player){

if(player==3){
	printf("GREEN ");
}
else if(player==0){
	printf("YELLOW ");
}
else if(player==1){
	printf("BLUE ");
}
else if(player==2){
	printf("RED ");
}
}
int dice_roll(){
	return (rand()%6)+1;
}

void initialize(Player* players)
{
	int i,j;
	for( i=0;i<PLAYERS;i++){
		for( j=0;j<PIECES;j++)
		{
            players[i].pieces[j]=-1;
            players[i].choosePieces[j]=0;
            players[i].safeZonePieces[j]=false;
            players[i].winPieces[j]=false;
            players[i].safeZonePositions[j]=0;
            players[i].Xpoint[j]=false;

            //CS-1 Rule
            players[i].clockWise[j]=true;
		}
		players[i].boardcount=0;
        players[i].homecount=0;
        players[i].startPosition=player_start_positions[i];
        players[i].getExtraRool=false;
        

	}
   
}

void initialize_mystery_cell(MysteryCell* cell) {
    cell->position = -1;  // Initially, it's not on the board
    cell->turns_left = 0; // No turns left until it spawns
}


//initializing mystery cell
void initialize_game(MysteryCell* game) {
    srand(time(NULL));
    initialize_mystery_cell(game);

    
}
//making of mysterycell
void spawn_mystery_cell(MysteryCell* cell, int rounds_passed, Player* players) {
    if (rounds_passed >= 2 && cell->position == -1) {
        while (1) {
            cell->position = rand() % HOME_PATH_START;
            cell->turns_left = 16;

            int valid_position = 1;  // Assume position is valid initially

            // Check if the generated position is occupied by any player's piece
            for (int i = 0; i < PLAYERS; i++) {
                for (int j = 0; j < PIECES; j++) {
                    // Check if the position matches any player's piece position
                    if (players[i].pieces[j] == cell->position) {
                        // Check if the position falls within a restricted area
                        if ((cell->position >= 27 && cell->position <= 32) || 
                            (cell->position >= 14 && cell->position <= 19) || 
                            (cell->position >= 40 && cell->position <= 45) || 
                            (cell->position >= 1 && cell->position <= 6)) {
                            valid_position = 0;  // Mark as invalid position
                            break;
                        }
                    }
                }
                if (!valid_position) {
                    break;  // Exit the outer loop as well
                }
            }

            // If a valid position is found, exit the while loop
            if (valid_position) {
                printf("Mystery cell has spawned in location L%d and will be at this location for the next four rounds.\n", cell->position);
                break;
            }
        }
    }
}

void move_mystery_cell(MysteryCell* cell, Player* players) {
    
    if (cell->turns_left > 0) {
        cell->turns_left--;
    }
    
    // If the mystery cell's turns have run out, move it to a new position
    if (cell->turns_left == 0) {
        while (1) {
            cell->position = rand() % HOME_PATH_START;
            cell->turns_left = 16;

            int valid_position = 1;  // Assume position is valid initially

            // Check if the generated position is occupied by any player's piece
            for (int i = 0; i < PLAYERS; i++) {
                for (int j = 0; j < PIECES; j++) {
                    // Check if the position matches any player's piece position
                    if (players[i].pieces[j] == cell->position) {
                        // Check if the position falls within a restricted area
                        if ((cell->position >= 27 && cell->position <= 32) || 
                            (cell->position >= 14 && cell->position <= 19) || 
                            (cell->position >= 40 && cell->position <= 45) || 
                            (cell->position >= 1 && cell->position <= 6)) {
                            valid_position = 0;  // Mark as invalid position
                            break;
                        }
                    }
                }
                if (!valid_position) {
                    break;  // Exit the outer loop as well
                }
            }

            // If a valid position is found, exit the while loop
            if (valid_position) {
                printf("Mystery cell has moved to location L%d and will be at this location for the next four rounds.\n", cell->position);
                break;
            }
        }
    }
}

void play_round(MysteryCell* game,int rounds_passed,Player* players){
    spawn_mystery_cell(game,rounds_passed,players);
    
    if (game->position != -1) {
        move_mystery_cell(game,players);
    }
}
int trigger_mystery_effect(Player* player, int piece_index,int player_index,Pieces* pieces,Color* color) {
    int effect = rand() % 5;  // Randomly select one of the five effects
    int mystery_position;

    switch (effect) {
        case 0:  // Bhawana
            mystery_position = 9;  // Define Bhawana position
            printf("%s's piece %s teleported to bhawana.\n",color->player1[player_index],pieces->arr[player_index][piece_index]);
            int outcome=rand()%2; //0 for sick and 1 for enegized
            if(outcome==1){
                player->energized_turns_left=4;
                printf("piece got energized at bhawana.\n");
                }else{
                    player->sick_turns_left=4;
                    printf("piece got sick at bhawana.\n");
                }
            
            break;
        case 1:  // Kotuwa
            mystery_position =27 ;  // Define Kotuwa position
            printf("%s's piece %s teleported to kotuwa.\n",color->player1[player_index],pieces->arr[player_index][piece_index]);
            break;
        case 2:  // Pita Kotuwa
            mystery_position = 47;  // Define Pita Kotuwa position
            printf("%s's piece %s teleported to Pita-Kotuwa\n",color->player1[player_index],pieces->arr[player_index][piece_index]);
             if(player->clockWise[piece_index]==true){
                player->clockWise[piece_index]==false;
                
            }else{
                player->pieces[piece_index]==27;//teleport to kotuwa
            }
            
            break;
        case 3:  // Color X
            mystery_position =player_start_positions[player_index]; 
            printf("%s's piece %s teleported to X.\n",color->player1[player_index],pieces->arr[player_index][piece_index]);
            
            break;
        case 4:  // Approach
            mystery_position =player_approach_position[player_index];
            printf("%s's piece %s teleported to approach.\n",color->player1[player_index],pieces->arr[player_index][piece_index]);
            break;
    }

    printf("%s player lands on a mystery cell and is teleported to %d\n",color->player1[player_index], mystery_position);
    player->pieces[piece_index] = mystery_position;
    return player->pieces[piece_index];
}
int check_mystery_cell(MysteryCell* game, Player* player,int piece_index,int player_index,Pieces* pieces,Color *color) {
    if (player->pieces[piece_index] == game->position) {
        return trigger_mystery_effect(player, piece_index,player_index,pieces,color);
    }
    return player->pieces[piece_index];
}




//move piece clockwise

int move_piece_clockwise(Player* player,int piece_index,int dice_roll,Player* players,Pieces* pieces,Color* color,int player_index,MysteryCell* game){
    int start_pos=player_start_positions[player_index];
//calculating the new position
	int new_pos=player->pieces[piece_index]+dice_roll;
	//if the piece move beyond the board size set it to win condition(home)
	
		if(new_pos>=HOME_PATH_START){
			new_pos=(new_pos%HOME_PATH_START);
            player->Xpoint[piece_index]=true;
		}


        int blockCount=0;
         int currentPosition=-1;
         int pieceDiff=-1;
         int tempBlockCount=0;

        for(int i = 0; i < PLAYERS; i++){

            if(i != player_index){
                for(int j= 0; j <PIECES; j++ ){
                    if(player->pieces[piece_index] > 0 && player->pieces[piece_index] < players[i].pieces[j] && players[i].pieces[j] <= new_pos){
                           blockCount=0;
                           for(int k = 0; k < PIECES; k++){
                                if(k != j){
                                    if(players[i].pieces[j]==players[i].pieces[k]){
                                        blockCount++;
                                    }
                                }
                           }
                           if(blockCount > 1){
                            
                                int diff=players[i].pieces[j]- player->pieces[piece_index];
                                    if(diff <pieceDiff){
                                        tempBlockCount=blockCount;
                                        pieceDiff=diff;
                                        currentPosition=j;
                                    }
                            
                            
                           }


                    }
                }
               
            }
            
        }
        
        if(tempBlockCount){
            printf("Blocked");
        }
        
        //different greater than home path return it
        if(player->Xpoint[piece_index] && new_pos -(start_pos - 2) > BOARD_SIZE-HOME_PATH_START){
             return -999;
        }

        if(player->Xpoint[piece_index] && new_pos > start_pos-2){
            player->safeZonePieces[piece_index]=true;

            player->safeZonePositions[piece_index]=new_pos-(start_pos-2);

            printf("%s comes under safe zone. player position is %d\n ",color->player1[player_index],new_pos);
        }

        return new_pos;
}

//move piece anticlockwise

int move_piece_anticlockwise(Player* player,int piece_index,int dice_roll,Player* players,Pieces* pieces,Color* color,int player_index,MysteryCell* game){
    int start_pos=player_start_positions[player_index];
      //calculating the new position
		int new_pos=player->pieces[piece_index]-dice_roll;
        
	//if the piece move beyond the board size set it to win condition(home)
		if(new_pos<=0){
			new_pos=HOME_PATH_START - abs((new_pos%HOME_PATH_START));
            player->Xpoint[piece_index]=true;
		}

        int blockCount=0;
         int currentPosition=-1;
         int pieceDiff=-1;
         int tempBlockCount=0;

        for(int i = 0; i < PLAYERS; i++){

            if(i != player_index){
                for(int j= 0; j <PIECES; j++ ){
                    if(player->pieces[piece_index] > 0 && player->pieces[piece_index] > players[i].pieces[j] && players[i].pieces[j] >= new_pos){
                           blockCount=0;
                           for(int k = 0; k < PIECES; k++){
                                if(k != j){
                                    if(players[i].pieces[j]==players[i].pieces[k]){
                                        blockCount++;
                                    }
                                }
                           }
                           if(blockCount > 1){
                            
                            int diff=player->pieces[piece_index]-players[i].pieces[j];
                                if(diff <pieceDiff){
                                    tempBlockCount=blockCount;
                                    pieceDiff=diff;
                                    currentPosition=j;
                                }
                            
                            
                           }


                    }
                }
               
            }
            
        }
        if(tempBlockCount){
            printf("blocked.\n");
        }
        
        //different greater than home path return it
        if(player->Xpoint[piece_index]==true && (start_pos - 2) -new_pos > BOARD_SIZE-HOME_PATH_START){
            return -999;
        }

        if(player->Xpoint[piece_index]==true && new_pos < start_pos-2){
            
            player->safeZonePieces[piece_index]=true;

            player->safeZonePositions[piece_index]=abs(new_pos-(start_pos-2));

            printf("%s comes under safe zone. player position is %d\n ",color->player1[player_index],new_pos);
        }

        return new_pos;
		
}
void move_pieces(Player* player,int piece_index,int dice_roll,Player* players,Pieces* pieces,Color* color,int player_index,MysteryCell* game ){
    int move_value = dice_roll;
    bool teleported_to_bhavana = false;

    // Check if the piece lands on a mystery cell and handle it accordingly
    int mystery_effect = check_mystery_cell(game, player, piece_index, player_index, pieces, color);
    if (mystery_effect == 9) {  // Assuming BHAVANA_EFFECT is a constant that identifies the Bhavana effect
        teleported_to_bhavana = true;
        move_value = dice_roll;  // Start with the dice roll value

        // Apply Bhawana effects only if the piece is teleported to Bhavana
        if (player->energized_turns_left > 0) {
            move_value *= 2;
            player->energized_turns_left--;
        } else if (player->sick_turns_left > 0) {
            move_value /= 2;
            player->sick_turns_left--;
        }
    } else {
        move_value = dice_roll;  // No adjustment, just the dice roll value
    }

    int new_pos = mystery_effect + move_value;

   
	//moving the piece on the board
	 if(player->pieces[piece_index]!=-1){
        
        //if player move piece through clockwise
	   if(player->clockWise[piece_index]==true){
            new_pos=  move_piece_clockwise(player,piece_index,move_value, players,pieces,color,player_index, game);
	    printf("%s  moves %s from location L%d to L%d by %d units in clockwise direction.\n",color->player1[player_index],pieces->arr[player_index][piece_index],player->pieces[piece_index],new_pos,move_value);
         

       }else{
          new_pos=  move_piece_anticlockwise(player,piece_index,move_value, players,pieces,color,player_index,game);
	  printf("%s  moves %s from location L%d to L%d by %d units in counterclockwise direction.\n",color->player1[player_index],pieces->arr[player_index][piece_index],player->pieces[piece_index],new_pos,move_value);
		
       }
          if(new_pos ==-999){
                return;
            }
      

		player->pieces[piece_index]=new_pos;

		if(	player->safeZonePositions[piece_index] == BOARD_SIZE-HOME_PATH_START){
			player->winPieces[piece_index]=true;
			player->homecount++;
			printf("%s's piece %s reached home!!!\n",color->player1[player_index],pieces->arr[player_index][piece_index]);
			
		}
		
	
	//checking if the piece landed on another player's piece
	if(player->safeZonePositions[piece_index] ==0){
        int i,j;
        for ( i=0;i<PLAYERS;i++){
            if(i!=player_index){
                for( j=0;j<PIECES;j++){
                    if(players[i].pieces[j]==new_pos && players[i].safeZonePieces[j] == false){
                        //current player get extra  roll chance
                       player->getExtraRool=true;
                       //send the opponent piece back to the home & reset other player details
                        players[i].pieces[j]=-1;
                        players[i].choosePieces[j]=0;
                         player[i].clockWise[j]=true;
                          printf("Home count %d \n",players[i].boardcount);
                        players[i].boardcount=players[i].boardcount - 1;
                        printf("%s captured %s's piece %s!!!  \n",color->player1[player_index],color->player1[i],pieces->arr[i][j]);
                        // players[i].homecount=players[i].homecount -1;
                         players[i].clockWise[j]=false;
                         players[i].Xpoint[j]=false;
                        break;
                    }
                }
            }
        }
	 }
  }
}

int check_win(Player* player,int* rank,int player_index){
	if (player->homecount==PIECES){
		rank[player_index]=1;//mark player as finished
		return 1;
	}
	return 0;
}

void display_rankings(int* rank,Color* color){
	printf("game over! final rankings:\n");
	for(int place=1;place<=PLAYERS;place++){
		for(int i=0;i<PLAYERS;i++){
			if(rank[i]==place){
				printf("%d place: %s \n",place,color->player1[i]);
			}
		}
	}
}

void assignTurningType(Player* player,int dice_index){
    //If  the rand value is 0 closkwise is true otherwise false
    int chooseOrder=rand() % TURNING_TYPES;
    if(chooseOrder == 0){
        player->clockWise[dice_index]=true;
    }else{
        player->clockWise[dice_index]=false;
    }
}

//select one piece from base
void  select_piece(Player* player,int baseCount){
    
    if(baseCount == 0){

        int piecechoose;
        piecechoose=rand() % PIECES ;
        player->boardcount = player->boardcount + 1;
        player->pieces[piecechoose]=player->startPosition;
        player->choosePieces[piecechoose]=1;

         assignTurningType(player,piecechoose);
        
           return;
    }
 
    int piecechoose=rand() % PIECES;
    while(player->choosePieces[piecechoose] != 0 ){
        piecechoose=rand() % PIECES;
     
    }
    player->boardcount =player->boardcount + 1;
    player->pieces[piecechoose]=player->startPosition;
     player->choosePieces[piecechoose]=1;

     assignTurningType(player,piecechoose);
    

    
}


int player_turn(Player* player, int dice_roll){
	int piece_to_move=-1;
	int max_position=-1;
	
	int all_in_base=1;
   
	//check for pieces on the board that caan move to a safe position or are close to home
   if(player->boardcount == player->homecount ){
    if(dice_roll == 6){
        select_piece(player,player->boardcount);
    }

   }
 
 
 //check only once piece avaiable in board
    else if(player->boardcount == 1){
        if(dice_roll == 6){
            int chooseWay=rand() % 2;
            //if it's zero user select new dice from base other wise move a piece from it's board
            if(chooseWay == 0){
                select_piece(player,player->boardcount);
            }else{
                printf("Problem\n");
              
                piece_to_move=1;
            }

        }else{
            piece_to_move=1;
        }
    
    //if more than one pieces in the board
   }else if(player->boardcount > 1 )
    {
        if(dice_roll == 6){
            if(player->boardcount != PIECES ){
                int chooseWay=rand() % 2;
                if(chooseWay == 0){
                    
                    select_piece(player,player->boardcount);
                   
                }else{
                     piece_to_move=1;
                }    

            }else{
                 piece_to_move=1;
            }
   
        }else{
           piece_to_move=1;

        }
    }

    if(piece_to_move == 1){


        //choose one dice
        int piecechoose=rand() % PIECES;
      
       
       //check the pieces available in the board 
            while(player->choosePieces[piecechoose] != 1 || player->winPieces[piecechoose]==true){

                piecechoose=rand() % PIECES;
            }
        

     
        piece_to_move=piecechoose;
    }
	

    return  piece_to_move;  
}


// Function to display full board state after each round
void display_board_state(Player* players, Pieces* pieces, Color* color, int turn_number) {
    printf("\n-----Board state after turn %d-----\n", turn_number);

    for (int i = 0; i < PLAYERS; i++) {
        printf("%s player: ", color->player1[i]);
        
        // Flag to check if the player has any pieces in the home path
        bool has_home_pieces = false;
        
        for (int j = 0; j < PIECES; j++) {
            if (players[i].pieces[j] == -1) {
                printf("%s (Base) ", pieces->arr[i][j]);
            } else if (players[i].winPieces[j] == true) {
                printf("%s (Home) ", pieces->arr[i][j]);
                has_home_pieces = true; // Set the flag to true if the piece is in the home path
            } else {
                printf("%s (L%d) ", pieces->arr[i][j], players[i].pieces[j]);
            }
        }
        
        // Print additional message if the player has pieces in the home path
        if (has_home_pieces) {
            printf("-- Player %s has pieces in the Home Path! --", color->player1[i]);
        }
        
        printf("\n");
    }

    printf("-----------------------------------------------------------\n");
}


void setup_players(Player players[], Color *name, Pieces *mystruct) {
    for (int n = 0; n < PLAYERS; n++) {
        printf("The %s player has 4 pieces named ", name->player1[n]);
        for (int l = 0; l < 4; l++) {
            printf("%s ", mystruct->arr[n][l]);
        }
        printf("\n");
    }
}

int determine_starting_player() {
    int max = 0, maxplayer = 0;
    for (int i = 0; i < PLAYERS; i++) {
        printplayer(i);
        printf(" rolls ");
        int dice = dice_roll();
        printf("%d\n", dice);
        if (max < dice) {
            max = dice;
            maxplayer = i;
        }
    }
    printplayer(maxplayer);
    printf(" player has the highest roll and will begin the game.\n");
    return maxplayer;
}

void assign_last_rank(Player players[], int rank[], int *current_rank, Color *name) {
    for (int p = 0; p < PLAYERS; p++) {
        if (rank[p] == 0) {  // find the player who hasn't finished
            rank[p] = (*current_rank)++;
            printf("%s player automatically finishes the game and takes the 4th place.\n", name->player1[p]);
            display_rankings(rank, name);
            exit(0);  // end the game
        }
    }
}

void player_turn_logic(Player players[], int *currentPlayer, int *rank, int *current_rank, Color *name, Pieces *mystruct, MysteryCell *game, int *turn_number, int *rounds_passed) {
    bool winPlayer = false;
    int keepRolling = 1;
    int consecutiveSixes = 0;

    while (keepRolling || players[*currentPlayer].getExtraRool) {
        keepRolling = 0;
        if (players[*currentPlayer].getExtraRool) {
            players[*currentPlayer].getExtraRool = false;
        }

        if (rank[*currentPlayer] != 0) {
            printf("%s player finished the game and is in position %d.\n", name->player1[*currentPlayer], rank[*currentPlayer]);
            break;
        }

        printplayer(*currentPlayer);
        printf("'s turn.\n");

        int dice = dice_roll();
        printf("%s rolls %d\n", name->player1[*currentPlayer], dice);

        if (dice == 6) {
            consecutiveSixes++;
            if (consecutiveSixes == CONSECUTIVE_SIXES) {
                printf("%s rolled 6 %d times in a row! Turn is passed to the next player.\n", name->player1[*currentPlayer], CONSECUTIVE_SIXES);
                break;
            }
        }

        int piece_index = player_turn(&players[*currentPlayer], dice);

        if (piece_index == -1) {
            printf("No valid piece to move for %s player on the board.\n", name->player1[*currentPlayer]);
            break;
        } else {
            printf("Player %s chooses piece %d to move.\n", name->player1[*currentPlayer], piece_index);
        }

        move_pieces(&players[*currentPlayer], piece_index, dice, players, mystruct, name, *currentPlayer, game);

        if (check_win(&players[*currentPlayer], rank, *currentPlayer)) {
            rank[*currentPlayer] = (*current_rank)++;
            printf("%s player finished the game and is in position %d.\n", name->player1[*currentPlayer], rank[*currentPlayer]);

            if (*current_rank > PLAYERS - 1) {
                assign_last_rank(players, rank, current_rank, name);
            }
        }

        if (dice == 6 && consecutiveSixes < CONSECUTIVE_SIXES) {
            keepRolling = 1;
            printf("%s rolls a 6 and gets another chance to roll....\n", name->player1[*currentPlayer]);
        }
    }

    if (!winPlayer) {
        display_board_state(players, mystruct, name, *turn_number);
    }
    *rounds_passed = *turn_number / 4;
    play_round(game, *rounds_passed, players);
    (*turn_number)++;
    *currentPlayer = (*currentPlayer + 1) % PLAYERS;
}

void game_loop(Player players[], MysteryCell *game, Color *name, Pieces *mystruct) {
    int rank[PLAYERS] = {0};
    int current_rank = 1;
    int currentPlayer = determine_starting_player();
    int turn_number = 1;
    int rounds_passed = 0;

    while (1) {
        player_turn_logic(players, &currentPlayer, rank, &current_rank, name, mystruct, game, &turn_number, &rounds_passed);
        if (current_rank == PLAYERS) {
            assign_last_rank(players, rank, &current_rank, name);
        }
    }
}
