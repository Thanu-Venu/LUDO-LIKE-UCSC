#ifndef TYPES_H
#define TYPES_H

#define BOARD_SIZE 58
#define PIECES 4
#define PLAYERS 4
#define TURNING_TYPES 2

#define HOME_PATH_START 52
#define CONSECUTIVE_SIXES 3

#define START_POSITION_YELLOW 2
#define START_POSITION_BLUE 15
#define START_POSITION_RED 28
#define START_POSITION_GREEN 41


#define approach_position_YELLOW 0
#define approach_position_BLUE 13
#define approach_position_RED 26
#define approach_position_GREEN 39
extern int player_start_positions[PLAYERS];
extern int player_approach_position[PLAYERS];



typedef struct {
	char player1[4][7];
}Color;

 typedef struct {
	int boardcount;
	int homecount;
	int pieces[4];
    int choosePieces[4];
    bool safeZonePieces[4];
    bool winPieces[4];
    int safeZonePositions[4];
    bool Xpoint[4];
    bool  getExtraRool;
    bool clockWise[4];
    int startPosition;
    int energized_turns_left;
    int sick_turns_left;
    int kotuwa_turns_left;
    int is_active;
}Player;

typedef struct {
    char arr[4][4][3];  // Each string needs 3 chars (2 for 'R1' + 1 for '\0')
}Pieces;

typedef struct {
    int position;    // Position of the mystery cell (-1 means not on the board)
    int turns_left;// Number of turns before it moves to a new location
    
} MysteryCell;
#endif // TYPES_H
