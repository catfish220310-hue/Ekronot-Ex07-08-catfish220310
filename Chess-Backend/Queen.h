#pragma once

#include "Piece.h"

class Queen : public Piece
{
public:
	Queen(int color);
	virtual int move(Move move, Board& board, int turn) override;
};