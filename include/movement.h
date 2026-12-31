#pragma once

#include "board.h"
#include "player.h"

#include <vector>

// Movement helpers
bool isValidPosition(Pos selected);
std::vector<Pos> getPlayerPath(int player);
int findPosition(const std::vector<Pos>& path, Pos selected);

// Main movement function
void move(vvi& board, int player, Pos selected);