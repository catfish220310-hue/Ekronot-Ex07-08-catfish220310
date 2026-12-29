#include "Piece.h"

// Constructor - initializes the piece's type and color
Piece::Piece(char type, int color) : _color(color)
{
    // Convert the piece symbol to uppercase if the color is 1
    _type = (color == 0) ? static_cast<char>(type - ('a' - 'A')) : type;
}

// Returns the color of the piece
int Piece::color() const
{
    return _color;
}

// Returns the symbol representing the piece's type
char Piece::type() const
{
    return _type;
}