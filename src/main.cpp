#include <iostream>
#include <exception>

#include "board.h"
#include "movement.h"

using namespace std;

int main()
{
    vvi board = initBoard();
    printBoard(board);

    try
    {
        move(board, 2, {2, 4});
        printBoard(board);
    }
    catch (const exception &e)
    {
        cerr << "Move error: " << e.what() << "\n";
    }

    try
    {
        move(board, 1, {1, 3});
        printBoard(board);
    }
    catch (const exception &e)
    {
        cerr << "Move error: " << e.what() << "\n";
    }
}