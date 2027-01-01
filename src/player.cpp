#include "player.h"

#include <stdexcept>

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
    if (player == 1) return isPlayer1Row(selected.first);
    if (player == 2) return isPlayer2Row(selected.first);
    return false;
}

int getNextPlayer(int currentPlayer) {
    if(currentPlayer == 1) return 2;
    if(currentPlayer == 2) return 1;
    throw std::invalid_argument("Invalid number: must be 1 or 2");
}

bool isPlayersTurn(int currentPlayer, int player) {
    if(currentPlayer != 1 && currentPlayer != 2) throw std::invalid_argument("Invalid Current Player.");
    if(player != 1 && player != 2) throw std::invalid_argument("Invalid player.");
    return currentPlayer == player;
}

int getCaptureRow(int player) {
    if(player == 1) return 1;
    if(player == 2) return 2;
    throw std::invalid_argument("Invalid Player");
}