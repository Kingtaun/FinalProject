#include "Move.h"

Move::Move(int fromX, int fromY, int toX, int toY) : fromX(fromX), fromY(fromY), toX(toX), toY(toY){}

int Move::getFromX(){
    return fromX;
}

int Move::getFromY(){
    return fromY;
}

int Move::getToX(){
    return toX;
}

int Move::getToY(){
    return toY;
}

Piece* Move::isCapture(Board board){
    if (board.getPiece(toX, toY) != nullptr){
        return board.getPiece(toX, toY);

    } else {
        return nullptr;
    }
}