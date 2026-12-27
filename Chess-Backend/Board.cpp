#include "Board.h"


Board::Board(int firstPlayer) 
{
    int i;
    int j;

	for (i = 0; i < FILES; ++i)
	{
		for (j = 0; j < RANKS; ++j)
		{
			_boardByPieces[r][c] = nullptr;
			_boardByChars[r * 8 + c] = '#'; 
		}
	}

    char whitePosition[8] = {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'};
    char blackPosition[8] = { 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R' };

    for (i = 0; i < 8; i++)
    {
        _boardByChars[0 * 8 + i] = whitePosition[i];
        _boardByChars[7 * 8 + i] = blackPosition[i];
    }

    _boardByPieces[0][0] = new Rook(0);
    _boardByPieces[0][1] = new Knight(0);
    _boardByPieces[0][2] = new Bishop(0);
    _boardByPieces[0][3] = new Queen(0);
    _boardByPieces[0][4] = new King(0);
    _boardByPieces[0][5] = new Bishop(0);
    _boardByPieces[0][6] = new Knight(0);
    _boardByPieces[0][7] = new Rook(0);

    _boardByPieces[7][0] = new Rook(1);
    _boardByPieces[7][1] = new Knight(1);
    _boardByPieces[7][2] = new Bishop(1);
    _boardByPieces[7][3] = new Queen(1);
    _boardByPieces[7][4] = new King(1);
    _boardByPieces[7][5] = new Bishop(1);
    _boardByPieces[7][6] = new Knight(1);
    _boardByPieces[7][7] = new Rook(1);

    for (int c = 0; c < 8; ++c)
    {
        _boardByPieces[1][c] = new Pawn(0);
        _boardByChars[1][c] = 'p';

        _boardByPieces[6][c] = new Pawn(1);
        _boardByChars[6][c] = 'P';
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
			delete _boardByPieces[i][j];
		}
	}
	delete[] _boardByChars;
}

Piece* Board::getPiece(int file, int rank)
{
	return _boardByPieces[file][rank];
}

void Board::move(int currFile, int currRank, int dstFile, int dstRank)
{
    Piece* tmp = _boardByPieces[currFile][currRank];
    _boardByPieces[currFile][currRank] = nullptr;
    _boardByPieces[dstFile][dstRank] = tmp;

    char tmp2 = _boardByChars[currFile * 8 + currRank];
    _boardByChars[currFile * 8 + currRank] = '#';
    _boardByChars[dstFile * 8 + dstRank] = tmp2;
}