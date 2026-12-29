#pragma once

#include <vector>
#include "move.h"

class Game
{
public:
	void initGame();
	void play();
private:
	bool _board;
	int _turn;
	vector<move> _moveHistory;
};