#pragma once

#include <vector>
#include <utility>

using vvi = std::vector<std::vector<int>>;
using Pos = std::pair<int, int>;

const int ROWS = 4;
const int COLS = 8;

// Board functionality
vvi initBoard();
void printBoard(const vvi& board);
int countBeads(const vvi& board);