#pragma once

#include "board.h"

// Player ownership helpers
bool isPlayer1Row(int row);
bool isPlayer2Row(int row);
bool ownsPosition(int player, Pos selected);