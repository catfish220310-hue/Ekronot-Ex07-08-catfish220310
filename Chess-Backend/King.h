#pragma once

#include "Piece.h"

class King : public Piece
{
public:
	King(int color);
	virtual int move(Move move, Board& board, int turn) override;
};