#include "King.h"
#include <cmath>

King::King(Color color, int x, int y) : Piece(PieceType::KING, color, x, y) {}

char King::getSymbol() {
    if (color == Color::WHITE){
        return 'K';
    } else {
        return 'k';
    }
}

bool King::isValidMove(Move move, Board board) {
    if (move.isCapture(board) != nullptr && move.isCapture(board)->getColor() != color){
        if (std::abs(move.getToX() - x) <= 1 && std::abs(move.getToY() - y) <= 1){
            return true;
        }
    } else if (move.isCapture(board) == nullptr){
        if (std::abs(move.getToX() - x) <= 1 && std::abs(move.getToY() - y) <= 1){
            return true;
        }
    }
    return false;
}