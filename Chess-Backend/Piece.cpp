#include "Piece.h"

Piece::Piece(char type, int color) : _color(color)
{
	_type = (color) ? static_cast<char>(type - ('a' - 'A')) : type;
}

int Piece::color() const
{
	return _color;
}

char Piece::type() const
{
	return _type;
}