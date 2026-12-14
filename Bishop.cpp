#include "Bishop.h"
#include <cmath>

Bishop::Bishop(Color color, int x, int y) : Piece(PieceType::BISHOP, color, x, y) {}

char Bishop::getSymbol() {
    if (color == Color::WHITE){
        return 'B';
    } else {
        return 'b';
    }
}

bool Bishop::isValidMove(Move move, Board board) {
    if (move.isCapture(board) != nullptr && move.isCapture(board)->getColor() != color){
        if (std::abs(move.getToX() - x) == std::abs(move.getToY() - y) && board.isPathClear(move)){
            return true;
        }
    } else if (move.isCapture(board) == nullptr){
        if (std::abs(move.getToX() - x) == std::abs(move.getToY() - y) && board.isPathClear(move)){
            return true;
        }
    }
    return false;
}