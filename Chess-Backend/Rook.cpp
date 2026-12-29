#include "Rook.h"
#include "BoardRules.h"

Rook::Rook(int color) : Piece('r', color)
{
}

int Rook::move(Move move, Board board)
{
	if (generalChecks(move, board, turn))
}

