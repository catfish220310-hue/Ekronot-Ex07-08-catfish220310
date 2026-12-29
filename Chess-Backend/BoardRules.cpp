#include "BoardRules.h"
#include "Piece.h"

int BoardRules::generalChecks(Move move, Board& board, int turn)
{
	int currFile = move.fromFile;
	int dstFile = move.dstFile;
	int currRank = move.fromRank;
	int dstRank = move.dstRank;

	const Piece* src = board.getPiece(move.fromFile, move.fromRank);
	const Piece* dst = board.getPiece(dstFile, dstRank);

	if (dstFile > 7 || dstRank > 7 || dstFile < 0 || dstRank < 0)
	{
		return 5;
	}
	if (currFile == dstFile && currRank == dstRank)
	{
		return 7;
	}
	if (src == nullptr || (dst != nullptr && ((src->color() == 0) == (dst->color() == 0))))
	{
		return 2;
	}
	if (src != nullptr && dst != nullptr &&	((src->color() == 0) == (dst->color() == 0)))
	{
		return 3;
	}
	return 0;
}

bool BoardRules::obstructed(Move move, Board& board)
{
	int currFile = move.fromFile;
	int dstFile = move.dstFile;
	int currRank = move.fromRank;
	int dstRank = move.dstRank;

	int jmpFile = (currFile < dstFile) ? 1 : (currFile > dstFile ? -1 : 0);
	int jmpRank = (currRank < dstRank) ? 1 : (currRank > dstRank ? -1 : 0);

	bool obstructed = false;

	currFile += jmpFile;
	currRank += jmpRank;

	while (currFile != dstFile || currRank != dstRank)
	{
		if (board.getPiece(currFile, currRank) != nullptr)
		{
			obstructed = true;
			break;
		}
		currFile += jmpFile;
		currRank += jmpRank;
	}

	return obstructed;
}

int BoardRules::isStraight(Move move, Board& board)
{
	bool straight = (move.fromFile - move.dstFile == 0) || (move.fromRank - move.dstRank == 0);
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

static int wouldBeInCheck(Move move, Board& board, int turn)
{
	Piece* dst = board.getPiece(move.dstFile, move.dstRank);
	board.move(move.fromFile, move.fromRank, move.dstFile, move.dstRank);

	char targetKing = (turn) ? 'K' : 'k';
	int kingFile = -1;
	int kingRank = -1;

	for (int i = 0; i < 8 && kingFile == -1; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			Piece* curr = board.getPiece(i, j);
			if (curr != nullptr && curr->type() == targetKing)
			{
				kingFile = i;
				kingRank = j;
				break;
			}
		}
	}

	bool inCheck = false;
	inCheck = rookLine(kingFile, kingRank, board);

	board.move(move.dstFile, move.dstRank, move.fromFile, move.fromRank);
	board.place(move.dstFile, move.dstRank, dst);

	return inCheck;
}

static bool check(Move move, Board& board, int turn)
{
	return wouldBeInCheck(move, board, !turn);
}

int rookLines[8][2] = { { 1,0 },{ 0, 1 },{ -1, 0 },{ 0,-1 },{ 1,1 },{ -1,1 },{ 1,-1 },{-1,-1} };
bool rookLine(int File, int Rank, Board& board)
{
	const Piece* curr;
	int color = board.getPiece(File, Rank)->color();
	char rook = (color) ? 'r' : 'R';
	char king = (color) ? 'k' : 'K';

	for (int i = 0; i < 8; i++)
	{
		int jmpFile = rookLines[i][0];
		int jmpRank = rookLines[i][1];

		int tmpFile = File + jmpFile;
		int tmpRank = Rank + jmpRank;
		bool firstStep = true;	

		while (tmpFile >= 0 && tmpFile < 8 && tmpRank >= 0 && tmpRank < 8)
		{
			curr = board.getPiece(tmpFile, tmpRank);
			if (curr)
			{
				if (i < 4)
				{
					if (curr->type() == rook)
					{
						return true;
					}
				}
				if (firstStep && curr->type() == king)
				{
					return true;
				}
				break; 
			}

			tmpFile += jmpFile;
			tmpRank += jmpRank;
			firstStep = false;
		}
	}
	return false;
}