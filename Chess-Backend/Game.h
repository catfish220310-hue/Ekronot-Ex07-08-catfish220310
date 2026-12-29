#pragma once

#include <vector>
#include "move.h"
#include "Board.h"
#include <string.h>


class Game
{
public:
	Game();
	void initGame();
	int play(std::string move);
	void incTurn();
private:
	Board _board;
	int _turn;
	std::vector<Move> _moveHistory;
};