#include "movement.h"

#include <stdexcept>
#include <iostream>

using namespace std;

// Position validation
bool isValidPosition(Pos selected) {
    return selected.first >= 0 && selected.first < ROWS &&
           selected.second >= 0 && selected.second < COLS;
}

// Generate player's movement path
vector<Pos> getPlayerPath(int player) {

    if (player != 1 && player != 2) {
        throw invalid_argument("Invalid player number.");
    }

    vector<Pos> path;

    if (player == 1) {
        for (int i = 0; i < 8; i++)
            path.push_back({1, i});

        for (int i = 7; i >= 0; i--)
            path.push_back({0, i});

    } else {
        for (int i = 7; i >= 0; i--)
            path.push_back({2, i});

        for (int i = 0; i < 8; i++)
            path.push_back({3, i});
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