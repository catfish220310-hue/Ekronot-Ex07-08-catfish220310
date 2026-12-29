#include "Move.h"

Move::Move(int fromFile, int fromRank, int dstFile, int dstRank) : fromFile(fromFile), fromRank(fromRank), dstFile(dstFile), dstRank(dstRank) 
{}

Move Move::parseString(std::string& move)
{ 
	int fromFile = move[0] - 'a';
	int fromRank = move[1] - '0';
	int dstFile = move[2] - 'a';
	int dstRank = move[3] - '0';

	return Move(fromFile, fromRank, dstFile, dstRank)
}