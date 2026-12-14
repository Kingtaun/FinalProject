#include "Queen.h"
#include <cmath>

Queen::Queen(Color color, int x, int y) : Piece(PieceType::QUEEN, color, x, y) {}

char Queen::getSymbol() {
    if (color == Color::WHITE){
        return 'Q';
    } else {
        return 'q';
    }
}

bool Queen::isValidMove(Move move, Board board) {
    if (board.isPathClear(move)){
        if (move.isCapture(board) != nullptr && move.isCapture(board)->getColor() != color){
            if (move.getToX() == x || move.getToY() == y || std::abs(move.getToX() - x) == std::abs(move.getToY() - y)){
                return true;
            }
        } else if (move.isCapture(board) == nullptr){
            if (move.getToX() == x || move.getToY() == y || std::abs(move.getToX() - x) == std::abs(move.getToY() - y)){
                return true;
            }
        }
    }
    return false;
}