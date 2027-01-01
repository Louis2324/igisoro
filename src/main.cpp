#include <iostream>
#include <exception>

#include "board.h"
#include "movement.h"
#include "player.h"


using namespace std;

int main() {
    vvi board = initBoard();
    int currentPlayer = 1; 

    printBoard(board);

    try {
      if(isPlayersTurn(currentPlayer, 1)) {
        move(board, currentPlayer, {1,3});
        currentPlayer = getNextPlayer(currentPlayer);
        printBoard(board);
      }
    } catch (const exception &e) {
        cerr << "Move error: " << e.what() << "\n";
    }

    try {
        if (isPlayersTurn(currentPlayer, 2)) {
            move(board, currentPlayer, {2, 4});
            currentPlayer = getNextPlayer(currentPlayer);
            printBoard(board);
        }
    } catch (const exception &e) {
        cerr << "Move error: " << e.what() << "\n";
    }

    return 0;
}