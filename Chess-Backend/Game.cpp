#include "Game.h"
#include <string.h>
#include "Move.h"
#include "Board.h"
#include "Piece.h"
#include "Rook.h"
#include "King.h"

Game::Game() : _turn(0) 
{}

int Game::play(std::string move)
{
	Move mov = Move::parseString(move);
	Piece* piece = _board.getPiece(mov.fromFile, mov.fromRank);
	if (piece == nullptr)
	{
		return 2;
	}
	int code = piece->move(mov, _board, _turn);
	if (code == 0 || code == 1)
	{
		_board.move(mov.fromFile, mov.fromRank, mov.dstFile, mov.dstRank);
		incTurn(); 
	}
	return code;
}

void Game::incTurn()
{
	_turn = 1 - _turn;
}