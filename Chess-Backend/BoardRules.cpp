#include "BoardView.h"

int generalChecks(int currFile, int currRank, int dstFile, int dstRank, int turn)
{
	if (dstFile > 7 || dstRank > 7)
	{
		return 5;
	}
	if (currFile == dstFile && currRank == dstRank)
	{
		return 7;
	}
	return 0;
}

bool isPathClear(int currFile, int currRank, int dstFile, int dstRank, Board& board)
{
	int jmpFile = (currFile < dstFile) ? 1 : (currFile > dstFile ? -1 : 0);
	int jmpRank = (currRank < dstRank) ? 1 : (currRank > dstRank ? -1 : 0);

	bool obstructed = false;

	currFile += jmpFile;
	currRank += jmpRank;

	while (currFile != dstFile || currRank != dstRank)
	{
		if (board->getPiece(currFile, currRank) != nullptr)
		{
			obstructed = true;
			break;
		}
		currFile += jmpFile;
		currRank += jmpRank;
	}

	return obstructed;
}

int horizontal(int currFile, int currRank, int dstFile, int dstRank)
{	
	bool straight = (currFile - dstFile == 0) || (currRank - dstRank == 0);
	if (!straight)
	{
		return 6;
	}

	return 0;
}

int diagonal(int currFile, int currRank, int dstFile, int dstRank)
{
	bool diagonal = (currFile - dstFile) == (currRank - dstRank);
	if (!diagonal)
	{
		return 6;
	}

	return 0;
}