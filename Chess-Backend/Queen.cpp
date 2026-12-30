#include "Queen.h"
#include "BoardRules.h"

Queen::Queen(int color) : Piece('q', color)
{
}

int Queen::move(Move move, Board& board, int turn)
{
    int check;

    // Perform general move validation
    check = BoardRules::generalChecks(move, board, turn);
    if (check)
    {
        return check;
    }

    // Check if the queen can move either horizontally, vertically or diagonally 
    check = BoardRules::isDiagonal(move);
    check = BoardRules::isStraight(move) ? check : 0;
    if (check)
    {
        return check;
    }

    // Check if another piece blocks the queen's path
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