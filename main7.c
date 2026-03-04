#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<time.h>
#include "gamelogic.h"

int main() {
    srand(time(0));

    Player players[PLAYERS];
    initialize(players);

    MysteryCell game;
    initialize_game(&game);

    Color name = {{"yellow", "blue", "red", "green"}};
    Pieces mystruct = {{
        {"Y1", "Y2", "Y3", "Y4"},
        {"B1", "B2", "B3", "B4"},
        {"R1", "R2", "R3", "R4"},
        {"G1", "G2", "G3", "G4"}
    }};

    setup_players(players, &name, &mystruct);
    game_loop(players, &game, &name, &mystruct);

    return 0;
}
