#include "BoardRules.h"
#include "Piece.h"

// Store the eight possible directions around the king
// The first four are straight and the last four are diagonal
int directions[8][2] = {
    { 1, 0 },{ 0, 1 },{ -1, 0 },{ 0, -1 },
    { 1, 1 },{ -1, 1 },{ 1, -1 },{ -1, -1 }
};

// Checks for threats from enemy rooks and the enemy king
bool linesOfAttack(int File, int Rank, Board& board)
{
    const Piece* curr;

    // Get the color of the king
    int color = board.getPiece(File, Rank)->color();
    
    // Determine the enemy piece symbols
    char rook = (color) ? 'r' : 'R';
    char king = (color) ? 'k' : 'K';
    char bishop = (color) ? 'b' : 'B';
    char queen = (color) ? 'q' : 'Q';

    const Piece* kingPiece = board.getPiece(File, Rank);

    // Check all eight directions
    for (int i = 0; i < 8; i++)
    {
        // Get the current direction
        int jmpFile = directions[i][0];
        int jmpRank = directions[i][1];

        // Start from the square next to the king
        int tmpFile = File + jmpFile;
        int tmpRank = Rank + jmpRank;
        bool firstStep = true;

        // Continue searching while inside the board
        while (tmpFile >= 0 && tmpFile < 8 &&
            tmpRank >= 0 && tmpRank < 8)
        {
            curr = board.getPiece(tmpFile, tmpRank);

            // Check if the current square contains a piece
            if (curr)
            {
                // Check for an enemy rook in straight directions
                if (curr->type() == rook && i < 4)
                {
                    return true;
                }

                // Check if the enemy king is one square away
                if (firstStep && curr->type() == king)
                {
                    return true;
                }

                //check for an enemy bishop 
                if (curr->type() == bishop && i >= 4)
                {
                    return true;
                }

                //check for enemy queen
                if (curr->type() == queen)
                {
                    return true;
                }
                // The current piece blocks further searching
                break;
            }

            // Continue to the next square in the same direction
            tmpFile += jmpFile;
            tmpRank += jmpRank;
            firstStep = false;
        }
    }

    // No threats were found in the checked directions
    return false;
}

// Performs general validation checks on the move
int BoardRules::generalChecks(Move move, Board& board, int turn)
{
    // Get the source and destination coordinates
    int currFile = move.fromFile;
    int dstFile = move.dstFile;
    int currRank = move.fromRank;
    int dstRank = move.dstRank;

    // Get the pieces at the source and destination
    const Piece* src = board.getPiece(move.fromFile, move.fromRank);
    const Piece* dst = board.getPiece(dstFile, dstRank);

    // Check if the destination is outside the board
    if (dstFile > 7 || dstRank > 7 || dstFile < 0 || dstRank < 0)
    {
        return 5;
    }

    // Check if the source and destination are the same
    if (currFile == dstFile && currRank == dstRank)
    {
        return 7;
    }

    // Check if the source is empty or both pieces have the same color
    if (src == nullptr || src->color() != turn)
    {
        return 2;
    }

    // Check if the destination contains a piece of the same color
    if (src != nullptr && dst != nullptr && ((src->color() == 0) == (dst->color() == 0)))
    {
        return 3;
    }

    // All general checks passed
    return 0;
}

// Checks if another piece blocks the path of the move
int BoardRules::obstructed(Move move, Board& board)
{
    // Get the source and destination coordinates
    int currFile = move.fromFile;
    int dstFile = move.dstFile;
    int currRank = move.fromRank;
    int dstRank = move.dstRank;

    // Calculate the movement direction for each axis
    int jmpFile = (currFile < dstFile) ? 1 : (currFile > dstFile ? -1 : 0);
    int jmpRank = (currRank < dstRank) ? 1 : (currRank > dstRank ? -1 : 0);

    int obstructed = 0;

    // Skip the starting square
    currFile += jmpFile;
    currRank += jmpRank;

    // Check all squares between the source and destination
    while (currFile != dstFile || currRank != dstRank)
    {
        // Check if a piece blocks the path
        if (board.getPiece(currFile, currRank) != nullptr)
        {
            obstructed = 6;
            break;
        }

        // Move to the next square
        currFile += jmpFile;
        currRank += jmpRank;
    }

    return obstructed;
}

// Checks if the move is horizontal or vertical
int BoardRules::isStraight(Move move)
{
    bool straight = (move.fromFile - move.dstFile == 0) ||
        (move.fromRank - move.dstRank == 0);

    // Return an error if the move is not straight
    if (!straight)
    {
        return 6;
    }

    return 0;
}

// Checks if the move follows one diagonal direction
int BoardRules::isDiagonal(Move move)
{
    // Compare the changes in file and rank
    bool diagonal = (move.fromFile - move.dstFile) && (move.fromRank - move.dstRank);

    // Return an error if the condition is not met
    if (!diagonal)
    {
        return 6;
    }

    return 0;
}

// Simulates a move to check if the player's king would be threatened
int BoardRules::wouldBeInCheck(Move move, Board& board, int turn)
{
    // Save the destination piece before making the move
    Piece* dst = board.getPiece(move.dstFile, move.dstRank);

    // Temporarily perform the move
    board.move(move.fromFile, move.fromRank, move.dstFile, move.dstRank);

    // Determine which king to search for
    char targetKing = (turn) ? 'K' : 'k';
    int kingFile = -1;
    int kingRank = -1;

    // Search the board for the player's king
    for (int i = 0; i < 8 && kingFile == -1; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            Piece* curr = board.getPiece(i, j);

            // Save the king's position once found
            if (curr != nullptr && curr->type() == targetKing)
            {
                kingFile = i;
                kingRank = j;
                break;
            }
        }
    }
    
    // Check for threats from enemy rooks and the enemy king
    bool inCheck = false;
    inCheck =  linesOfAttack(kingFile, kingRank, board);

    // Undo the temporary move
    board.move(move.dstFile, move.dstRank, move.fromFile, move.fromRank);

    // Restore the original destination piece
    board.place(move.dstFile, move.dstRank, dst);

    return inCheck ? 4 : 0;
}

// Checks if the move puts the opponent's king in check
int BoardRules::check(Move move, Board& board, int turn)
{
    return wouldBeInCheck(move, board, !turn) ? 1 : 0;
}

int BoardRules::mate(Move move, Board& board)
{
    return 1;
    //TODO
}