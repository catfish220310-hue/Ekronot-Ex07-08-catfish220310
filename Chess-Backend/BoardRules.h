#pragma once
	
#include "Board.h"
#include "Move.h"

class BoardRules
{ 
public:
	static int isStraight(Move move, Board& board);
	static int isDiagonal(Move move, Board& board);
	static int generalChecks(Move move, Board& board, int turn);
	static bool obstructed(Move move, Board& board);
	static bool wouldBeInCheck(Move move, Board& board, int turn);
	static bool check(Move move, Board& board, int turn);
};
