#pragma once
	
#include "Board.h"

class BoardView
{ 
public:
	static int isStraight(int currFile, int currRank, int dstFile, int dstRank, Board& board);
	static int isDiagonal(int currFile, int currRank, int dstFile, int dstRank, Board& board);
	static int generalChecks(int currFile, int currRank, int dstFile, int dstRank, int turn);
	static bool isPathClear(int currFile, int currRank, int dstFile, int dstRank, Board& board);
};
