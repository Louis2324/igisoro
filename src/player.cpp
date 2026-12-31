#include "player.h"

// Player 1 owns rows 0 and 1
bool isPlayer1Row(int row) {
    return row == 0 || row == 1;
}

// Player 2 owns rows 2 and 3
bool isPlayer2Row(int row) {
    return row == 2 || row == 3;
}

// Check whether a position belongs to a player
bool ownsPosition(int player, Pos selected) {
    if (player == 1) {
        return isPlayer1Row(selected.first);
    }

    if (player == 2) {
        return isPlayer2Row(selected.first);
    }

    return false;
}