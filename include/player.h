#pragma once

#include "board.h"

// Player ownership helpers
bool isPlayer1Row(int row);
bool isPlayer2Row(int row);
bool ownsPosition(int player, Pos selected);
int getNextPlayer(int currentPlayer);
bool isPlayersTurn(int currentPlayer, int player);
int getCaptureRow(int player);