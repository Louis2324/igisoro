#include <iostream>
#include <vector>
using namespace std;
using vvi = vector<vector<int>>;
using Pos = pair<int, int>;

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


//move helpers 
bool isPlayer1Row(int row) {
    return row == 0 || row == 1;
}

bool isPlayer2Row(int row) {
    return row == 2 || row == 3;
}

vector<Pos> getPlayerPath(int player) {
    int top = (player == 1) ? 1 : 2;
    int bottom = (player == 1) ? 0:3;

    vector<Pos> path;
    for(int i = 7 ; i>= 0 ; i--) {
        path.push_back({top, i});
    }

    for(int i = 0 ; i < 8 ; i++) {
        path.push_back({bottom , i});
    }

    return path;
}


int findPosition(const vector<Pos>& path , Pos selected) {
    for(int i = 0 ; i < path.size() ; i++) {
        if(path[i] == selected) return i;
    }
    return -1;
}

// move function

