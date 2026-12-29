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
	void place(int file, int rank, Piece* piece);
private:
	Piece *_board[FILES][RANKS];
};