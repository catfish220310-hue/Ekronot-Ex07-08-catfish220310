#pragma once
	
#include "Board.h"
#include "Move.h"

class BoardRules
{ 
public:
	static int isStraight(Move move);
	static int isDiagonal(Move move);
	static int generalChecks(Move move, Board& board, int turn);
	static int obstructed(Move move, Board& board);
	static int wouldBeInCheck(Move move, Board& board, int turn);
	static int check(Move move, Board& board, int turn);
	static int mate(Move move, Board& board);
};
