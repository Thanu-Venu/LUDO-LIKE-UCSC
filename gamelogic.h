#ifndef GAMELOGIC_H
#define GAMELOGIC_H
#include "types.h"
void  printplayer(int player);
int dice_roll();
void initialize(Player* players);
int move_piece_clockwise(Player* player,int piece_index,int dice_roll,Player* players,Pieces* pieces,Color* color,int player_index,MysteryCell* game);
int move_piece_anticlockwise(Player* player,int piece_index,int dice_roll,Player* players,Pieces* pieces,Color* color,int player_index,MysteryCell* game);
void move_pieces(Player* player,int piece_index,int dice_roll,Player* players,Pieces* pieces,Color* color,int player_index,MysteryCell* game );
int check_win(Player* player,int* rank,int player_index);
void display_rankings(int* rank,Color* color);
void assignTurningType(Player* player,int dice_index);
void  select_piece(Player* player,int baseCount);
int player_turn(Player* player, int dice_roll);
void display_board_state(Player* players, Pieces* pieces, Color* color, int turn_number);
void initialize_mystery_cell(MysteryCell* cell);
void initialize_game(MysteryCell* game);
void spawn_mystery_cell(MysteryCell* cell, int rounds_passed, Player* players);
void move_mystery_cell(MysteryCell* cell, Player* players);
void play_round(MysteryCell* game,int rounds_passed,Player* players);
int trigger_mystery_effect(Player* player, int piece_index,int player_index,Pieces* pieces,Color* color) ;
int check_mystery_cell(MysteryCell* game, Player* player,int piece_index,int player_index,Pieces* pieces,Color *color);
void setup_players(Player players[], Color *name, Pieces *mystruct);
int determine_starting_player();
void assign_last_rank(Player players[], int rank[], int *current_rank, Color *name);
void player_turn_logic(Player players[], int *currentPlayer, int *rank, int *current_rank, Color *name, Pieces *mystruct, MysteryCell *game, int *turn_number, int *rounds_passed);
void game_loop(Player players[], MysteryCell *game, Color *name, Pieces *mystruct);
#endif // GAMELOGIC_H
