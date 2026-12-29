#include "Board.h"
#include "King.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "Pawn.h"

// Constructor - initializes the chess board
Board::Board(int firstPlayer)
{
    // Initialize all squares to nullptr
    for (int r = 0; r < RANKS; ++r)
    {
        for (int c = 0; c < FILES; ++c)
        {
            _board[r][c] = nullptr;
        }
    }

    // Place player 0's main pieces
    _board[0][0] = new Rook(0);
    _board[0][1] = new Knight(0);
    _board[0][2] = new Bishop(0);
    _board[0][3] = new Queen(0);
    _board[0][4] = new King(0);
    _board[0][5] = new Bishop(0);
    _board[0][6] = new Knight(0);
    _board[0][7] = new Rook(0);

    // Place player 1's main pieces
    _board[7][0] = new Rook(1);
    _board[7][1] = new Knight(1);
    _board[7][2] = new Bishop(1);
    _board[7][3] = new Queen(1);
    _board[7][4] = new King(1);
    _board[7][5] = new Bishop(1);
    _board[7][6] = new Knight(1);
    _board[7][7] = new Rook(1);

    // Place the pawns of both players
    for (int c = 0; c < FILES; ++c)
    {
        _board[1][c] = new Pawn(0);
        _board[6][c] = new Pawn(1);
    }
}

// Destructor - frees the allocated memory of all pieces
Board::~Board()
{
    int i;
    int j;

    // Go through all squares on the board
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < 8; j++)
        {
            // Delete the piece at the current square
            delete _board[i][j];
        }
    }
}

// Returns a pointer to the piece at the given position
Piece* Board::getPiece(int file, int rank)
{
    return _board[file][rank];
}

// Moves a piece from its current position to a new position
void Board::move(int currFile, int currRank, int dstFile, int dstRank)
{
    // Save the current piece
    Piece* tmp = _board[currFile][currRank];

    // Clear the original square
    _board[currFile][currRank] = nullptr;

    // Place the piece at the destination square
    _board[dstFile][dstRank] = tmp;
}

// Places a given piece at the specified position
void Board::place(int file, int rank, Piece* piece)
{
    _board[file][rank] = piece;
}