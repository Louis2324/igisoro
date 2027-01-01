#include "capture.h"
#include "player.h"

#include <stdexcept>

using namespace std;

// Check whether a capture is possible
bool canCapture(
    const vvi& board,
    int player,
    Pos landingPosition,
    int completedMoves
) {
    // Validate player
    int captureRow = getCaptureRow(player);

    // Validate board dimensions
    if (board.size() != ROWS) throw invalid_argument("Invalid board dimensions.");
    
    for (const auto& row : board) {
        if (row.size() != COLS) throw invalid_argument("Invalid board dimensions.");
        
    }

    // Validate landing position
    int row = landingPosition.first;
    int col = landingPosition.second;

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        throw out_of_range("Invalid landing position.");
    }

    // First two completed turns cannot capture
    if (completedMoves < 2)  return false;

    // Landing must be in the player's capture row
    if (row != captureRow)  return false;

    // Landing hole must contain more than one bead
    if (board[row][col] <= 1) return false;


    // Determine opponent's rows
    int opponentTopRow = (player == 1) ? 2 : 0;
    int opponentBottomRow = (player == 1) ? 3 : 1;

    // Both opposing holes must contain at least one bead
    return board[opponentTopRow][col] > 0 && board[opponentBottomRow][col] > 0;
}


// Capture beads from the opponent's corresponding holes
void captureBeads(
    vvi& board,
    int player,
    Pos originalPosition,
    Pos landingPosition
) {
    int col = landingPosition.second;

    // Determine opponent's rows
    int opponentTopRow = (player == 1) ? 2 : 0;
    int opponentBottomRow = (player == 1) ? 3 : 1;

    // Collect all opposing beads
    int capturedBeads =
        board[opponentTopRow][col] +
        board[opponentBottomRow][col];

    // Empty the captured holes
    board[opponentTopRow][col] = 0;
    board[opponentBottomRow][col] = 0;

    // Transfer captured beads to the original position
    board[originalPosition.first][originalPosition.second] += capturedBeads;
}