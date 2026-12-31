
#include <iostream>
#include <vector>
#include <utility>
#include <stdexcept>

using namespace std;

using vvi = vector<vector<int>>;
using Pos = pair<int, int>;

const int ROWS = 4;
const int COLS = 8;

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

// Position validation
bool isValidPosition(Pos selected) {
    return selected.first >= 0 && selected.first < ROWS &&
           selected.second >= 0 && selected.second < COLS;
}

// Player ownership helpers
bool isPlayer1Row(int row) {
    return row == 0 || row == 1;
}

bool isPlayer2Row(int row) {
    return row == 2 || row == 3;
}

bool ownsPosition(int player, Pos selected) {
    if (player == 1) {
        return isPlayer1Row(selected.first);
    }

    if (player == 2) {
        return isPlayer2Row(selected.first);
    }

    return false;
}

// Generate player's movement path
vector<Pos> getPlayerPath(int player) {

    if (player != 1 && player != 2) {
        throw invalid_argument("Invalid player number.");
    }

    vector<Pos> path;

    if(player == 1) {
        for(int i = 0 ; i < 8 ; i++) path.push_back({1,i});
        for(int i = 7 ; i >= 0 ; i--) path.push_back({0,i});
    }else {
        for(int i = 7 ; i >= 0 ; i--) path.push_back({2,i});
        for(int i = 0 ; i < 8 ; i++) path.push_back({3,i});
    }

    return path;
}

// Find selected position in player's path
int findPosition(const vector<Pos>& path, Pos selected) {
    for (size_t i = 0; i < path.size(); i++) {
        if (path[i] == selected) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

// Move function with validation and relay sowing
void move(vvi& board, int player, Pos selected) {

    // 1. Validate board dimensions
    if (board.size() != ROWS) {
        throw invalid_argument("Invalid board: incorrect number of rows.");
    }

    for (const auto& row : board) {
        if (row.size() != COLS) {
            throw invalid_argument("Invalid board: incorrect number of columns.");
        }
    }

    // 2. Validate selected position
    if (!isValidPosition(selected)) {
        throw out_of_range("Selected position is outside the board.");
    }

    // 3. Validate player ownership
    if (!ownsPosition(player, selected)) {
        throw invalid_argument("Selected position does not belong to this player.");
    }

    // 4. Validate selected hole
    if (board[selected.first][selected.second] <= 1) {
        throw invalid_argument("Selected hole must contain more than one bead.");
    }

    // 5. Save initial bead count
    int initialBeads = countBeads(board);

    // 6. Get player's movement path
    vector<Pos> playerPath = getPlayerPath(player);

    // 7. Find selected position in path
    int currentIndex = findPosition(playerPath, selected);

    if (currentIndex == -1) {
        throw logic_error("Selected position was not found in player's path.");
    }

    // 8. Pick up beads
    int beads = board[selected.first][selected.second];
    board[selected.first][selected.second] = 0;

    // 9. Relay sowing
    while (true) {

        // Sow current batch
        while (beads > 0) {

            currentIndex = (currentIndex + 1) % playerPath.size();

            Pos currentPos = playerPath[currentIndex];

            board[currentPos.first][currentPos.second]++;

            beads--;
        }

        // Inspect last hole
        Pos lastPosition = playerPath[currentIndex];

        int lastRow = lastPosition.first;
        int lastCol = lastPosition.second;

        beads = board[lastRow][lastCol];

        // Stop if the last hole contains zero or one bead
        if (beads <= 1) {
            break;
        }

        // Pick up beads for another relay
        board[lastRow][lastCol] = 0;
    }

    // 10. Validate bead conservation
    int finalBeads = countBeads(board);

    if (initialBeads != finalBeads) {
        throw logic_error("Bead conservation violated!");
    }

    cout << "Move completed successfully.\n";
}

int main() {

    vvi board = initBoard();

    printBoard(board);

    try {
        move(board, 2, {2, 4});
        printBoard(board);
    }
    catch (const exception& e) {
        cerr << "Move error: " << e.what() << "\n";
    }


    try {
        move(board, 1, {1, 3});
        printBoard(board);
    }
    catch (const exception& e) {
        cerr << "Move error: " << e.what() << "\n";
    }

    return 0;
}


/*

player 1:
0 0 0 1 1 1 1 1 
4 4 4 0 5 5 5 0 

player 2: 
0 5 5 5 0 4 4 4 
1 1 1 1 1 0 0 0 

*/
