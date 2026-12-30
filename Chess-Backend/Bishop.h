#pragma once

#include "Piece.h"

class Bishop : public Piece
{
public:
	Bishop(int color);
	virtual int move(Move move, Board& board, int turn) override;
};