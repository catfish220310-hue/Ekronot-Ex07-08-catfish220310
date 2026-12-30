#include "Bishop.h"
#include "BoardRules.h"

Bishop::Bishop(int color) : Piece('b', color)
{
}

int Bishop::move(Move move, Board& board, int turn)
{
    int check;

    // Perform general move validation
    check = BoardRules::generalChecks(move, board, turn);
    if (check)
    {
        return check;
    }

    // Check if the bishop moves diagonally
    check = BoardRules::isDiagonal(move);
    if (check)
    {
        return check;
    }

    // Check if another piece blocks the bishop's path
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