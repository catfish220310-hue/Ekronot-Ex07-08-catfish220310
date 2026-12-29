#include "Rook.h"
#include "BoardRules.h"

// Constructor - initializes the rook with the given color
Rook::Rook(int color) : Piece('r', color)
{
}

// Checks if the rook's move is valid
int Rook::move(Move move, Board& board, int turn)
{
    int check;

    // Perform general move validation
    check = BoardRules::generalChecks(move, board, turn);
    if (check)
    {
        return check;
    }

    // Check if the rook moves horizontally or vertically
    check = BoardRules::isStraight(move, board);
    if (check)
    {
        return check;
    }

    // Check if another piece blocks the rook's path
    check = BoardRules::obstructed(move, board);
    if (check)
    {
        return check;
    }

    // Check if the move puts the player's king in check
    check = BoardRules::wouldBeInCheck(move, board, turn);
    if (check)
    {
        return check;
    }

    // Check if the move puts the opponent's king in check
    check = BoardRules::check(move, board, turn);
    if (check)
    {
        return check;
    }

    // The move is valid
    return 0;
}