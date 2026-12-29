#include "Move.h"
#include <string>

// Constructor - initializes the source and destination coordinates
Move::Move(int fromFile, int fromRank, int dstFile, int dstRank)
    : fromFile(fromFile), fromRank(fromRank),
    dstFile(dstFile), dstRank(dstRank)
{
}

// Converts a move string into a Move object
Move Move::parseString(std::string& move)
{
    // Convert the source coordinates to integers
    int fromFile = move[0] - 'a';
    int fromRank = move[1] - '1';

    // Convert the destination coordinates to integers
    int dstFile = move[2] - 'a';
    int dstRank = move[3] - '1';

    // Create and return the Move object
    return Move(fromFile, fromRank, dstFile, dstRank);
}