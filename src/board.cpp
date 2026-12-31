#include "board.h"
#include <iostream>
using namespace std;

// Board initialization
vvi initBoard() {
    vvi board(ROWS, vector<int>(COLS, 0));

    board[1] = vector<int>(COLS, 4);
    board[2] = vector<int>(COLS, 4);

    return board;
}

// Visualization helper
void printBoard(const vvi& board) {
    cout << "\n\n";

    for (const auto& line : board) {
        for (int el : line) {
            cout << el << " ";
        }
        cout << "\n";
    }
}

// Count all beads on the board
int countBeads(const vvi& board) {
    int total = 0;

    for (const auto& row : board) {
        for (int beads : row) {
            total += beads;
        }
    }

    return total;
}