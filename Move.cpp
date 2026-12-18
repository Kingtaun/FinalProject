#include "Move.h"
#include <stdexcept>

Move::Move(int fromX, int fromY, int toX, int toY) : fromX(fromX), fromY(fromY), toX(toX), toY(toY), promotion(false), promotionType(PieceType::QUEEN){}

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

bool Move::isPromotion(){
    return promotion;
}

void Move::setPromotion(PieceType type){
    if (type != PieceType::QUEEN && type != PieceType::ROOK && type != PieceType::BISHOP && type != PieceType::KNIGHT){
        throw std::invalid_argument("A pawn can only promote to a queen, rook, bishop, or knight.");
    }

    promotion = true;
    promotionType = type;
}

PieceType Move::getPromotionType(){
    return promotionType;
}

Piece* Move::isCapture(Board board){
    if (board.getPiece(toX, toY) != nullptr){
        return board.getPiece(toX, toY);

    } else {
        return nullptr;
    }
}