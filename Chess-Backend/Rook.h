#pragma once

#include "Piece.h"

class Rook : public Piece
{
public:
	Rook(int color);
	virtual int move(Move move, Board& board, int turn) override;
};