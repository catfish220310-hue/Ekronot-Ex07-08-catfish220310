#include "Board.h"

Board::Board(int firstPlayer)
{
    for (int r = 0; r < RANKS; ++r)
    {
        for (int c = 0; c < FILES; ++c)
        {
            _board[r][c] = nullptr;
        }
    }

    _board[0][0] = new Rook(0);
    _board[0][1] = new Knight(0);
    _board[0][2] = new Bishop(0);
    _board[0][3] = new Queen(0);
    _board[0][4] = new King(0);
    _board[0][5] = new Bishop(0);
    _board[0][6] = new Knight(0);
    _board[0][7] = new Rook(0);

    _board[7][0] = new Rook(1);
    _board[7][1] = new Knight(1);
    _board[7][2] = new Bishop(1);
    _board[7][3] = new Queen(1);
    _board[7][4] = new King(1);
    _board[7][5] = new Bishop(1);
    _board[7][6] = new Knight(1);
    _board[7][7] = new Rook(1);

    for (int c = 0; c < FILES; ++c)
    {
        _board[1][c] = new Pawn(0);
        _board[6][c] = new Pawn(1);
    }
}

Board::~Board()
{
	int i;
	int j;
	for (i = 0; i < 8; i++)
	{
		for (j = 0; j < 8; j++)
		{
			delete _board[i][j];
		}
	}
}

Piece* Board::getPiece(int file, int rank)
{
	return _board[file][rank];
}

void Board::move(int currFile, int currRank, int dstFile, int dstRank)
{
    Piece* tmp = _board[currFile][currRank];
    _board[currFile][currRank] = nullptr;
    _board[dstFile][dstRank] = tmp;
}

void Board::place(int file, int rank, Piece* piece)
{
    _board[file][rank] = piece;
}