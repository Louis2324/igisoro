#include <iostream>
#include <vector>
using namespace std;
using vvi = vector<vector<int>>;

// board initialization
vvi initBoard() {
    vvi board(4,vector<int>(8,0));

    board[1] = vector<int>(8, 4);
    board[2]  = vector<int>(8, 4);
    
    return board;
}

//visualization helper
void printBoard(const vvi& board) {
    cout<<"\n\n\n";
    for(auto line : board) {
        for(auto el : line) {
            cout<<el<<" ";
        }
        cout<<"\n";
    }
}
