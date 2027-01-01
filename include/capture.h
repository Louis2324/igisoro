#pragma once 

#include "board.h"

bool canCapture (
    const vvi& board, 
    int player , 
    Pos landingPosition, 
    int completedRows
);


void captureBeads (
    vvi& board,
    int player, 
    Pos originalPosition, 
    Pos landingPosition
);
