#include "Piece.h"

Piece::Piece(PieceType type, Color color, int x, int y) : type(type), color(color), x(x), y(y){}

PieceType Piece::getType(){
    return type;
}

Color Piece::getColor(){
    return color;
}

int Piece::getX(){
    return x;
}

int Piece::getY(){
    return y;
}

void Piece::setPosition(int x, int y){
    this->x = x;
    this->y = y;
    hasMoved = true;
}

bool Piece::getHasMoved(){
    return hasMoved;
}

void Piece::setHasMoved(bool moved){
    hasMoved = moved;
}