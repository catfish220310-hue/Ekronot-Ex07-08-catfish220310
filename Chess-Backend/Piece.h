#pragma once

#include <string>
#include "Move.h"
#include "Board.h"

class Piece
{
public:
	Piece(char type, int color);
	virtual ~Piece() {};
	int color() const;
	char type() const;

	virtual int move(Move move, Board& board, int turn) = 0;
protected:
	char _type;
	int _color;
};