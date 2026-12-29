#pragma once
#include <string>


class Move
{
public:
	Move(int fromFile, int fromRank, int dstFile, int dstRank);
	static Move parseString(std::string& move);

	int fromFile;
	int fromRank;
	int dstFile;
	int dstRank;
};