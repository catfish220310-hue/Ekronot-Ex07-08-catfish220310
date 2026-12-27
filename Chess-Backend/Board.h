#pragma once

class Piece;

#define RANKS 8
#define FILES 8

class Board
{
public:
	Board(int firstPlayer = 0);
	~Board();
	Piece* getPiece(int File, int Rank);
	void move(int currFile, int currRank, int dstFile, int dstRank);
private:
	Piece *_boardByPieces[FILES][RANKS];
	char _boardByChars[66];
};