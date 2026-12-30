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
    for(size_t i = 0 ; i < path.size() ; i++) {
        if(path[i] == selected) return i;
    }
    return -1;
}

/*
    move function 

    board is divided into two parts( arrays )
    row 1 (index 0) and row 2(index 1) are the part of player 1 
    row 3(index 2) and row 4(index 3) are the part of player 2, 
    standard moves follow these rules , pick a hole with an amount of beads x greater that 1.
    place the beads x over a strip of length x starting from the taken index + 1 , when done spreading the x beads
    check that the hole you're has exactly 1 bead to stop , or if more than 1 keep going up until a hole just has 1. 

    And for both player 1 and player 2 the initial direction is anti-clockwise
*/


void move(vvi& board, Pos selected) {

    // 1. Determine which player is moving
    bool isPlayerOne = isPlayer1Row(selected.first);
    int player = isPlayerOne ? 1 : 2;

    // 2. Get the player's movement path
    vector<Pos> playerPath = getPlayerPath(player);

    // 3. Find the selected hole in that path
    int currentIndex = findPosition(playerPath, selected);

    // 4. Pick up all beads from the selected hole
    int beads = board[selected.first][selected.second];
    board[selected.first][selected.second] = 0;
    

    // 5. Distribute the beads
    while (beads != 0) {
        currentIndex = (currentIndex + 1) % playerPath.size();
        Pos currentPos = playerPath[currentIndex];
        board[currentPos.first][currentPos.second] += 1;
        beads--;

    }

    // 6. Find the last hole where a bead was placed
    Pos lastPosition = playerPath[currentIndex];

    // 7. Inspect the last hole ( these are for checking if we're right to be removed once we're wrapping up)
    int lastRow = lastPosition.first;
    int lastCol = lastPosition.second;

    cout << "Last hole: (" << lastRow << ", " << lastCol << ")" << endl;
    cout << "Beads in last hole: " << board[lastRow][lastCol] << endl;
}


int main() {
    vvi board = initBoard();
    printBoard(board);
    move(board, {2, 7});
    printBoard(board);
    return 0;
}

