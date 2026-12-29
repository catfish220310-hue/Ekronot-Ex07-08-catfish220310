#include "King.h"
#include "Rook.h"
#include "BoardRules.h"
#include <cstdlib>

// Constructor - initializes the king with the given color
King::King(int color) : Piece('k', color)
{
}

// Checks if the king's move is valid
int King::move(Move move, Board& board, int turn)
{
    int check;

    // Perform general move validation
    check = BoardRules::generalChecks(move, board, turn);
    if (check)
    {
        return check;
    }

    // Check if the king moves more than one square vertically
    int ranks = std::abs(move.fromRank - move.dstRank);
    if (ranks > 1)
    {
        return 6;
    }

    // Check if the king moves more than one square horizontally
    int files = std::abs(move.fromFile - move.dstFile);
    if (files > 1)
    {
        return 6;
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