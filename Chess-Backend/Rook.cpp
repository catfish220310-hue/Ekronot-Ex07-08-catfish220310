#include "Rook.h"
#include "BoardRules.h"

Rook::Rook(int color) : Piece('r', color)
{
}

int Rook::move(Move move, Board& board, int turn)
{
	int check;
	
	check = BoardRules::generalChecks(move, board, turn);
	if (check)
	{
		return check;
	}
	check = BoardRules::isStraight(move, board);
	if (check)
	{
		return check;
	}
	check = BoardRules::obstructed(move, board);
	if (check)
	{
		return check;
	}
	check = BoardRules::wouldBeInCheck(move, board, turn);
	if (check)
	{
		return check;
	}
	check = BoardRules::check(move, board, turn);
	if (check)
	{
		return check;
	}
	return 0;
}

