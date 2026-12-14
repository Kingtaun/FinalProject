#include "Knight.h"
#include <cmath>

Knight::Knight(Color color, int x, int y) : Piece(PieceType::KNIGHT, color, x, y) {}

char Knight::getSymbol() {
    if (color == Color::WHITE){
        return 'N';
    } else {
        return 'n';
    }
}

bool Knight::isValidMove(Move move, Board board) {
    if (move.isCapture(board) != nullptr && move.isCapture(board)->getColor() != color){
        if ((std::abs(move.getToX() - x) == 2 && std::abs(move.getToY() - y) == 1) || (std::abs(move.getToX() - x) == 1 && std::abs(move.getToY() - y) == 2)){
            return true;
        }
    } else if (move.isCapture(board) == nullptr){
        if ((std::abs(move.getToX() - x) == 2 && std::abs(move.getToY() - y) == 1) || (std::abs(move.getToX() - x) == 1 && std::abs(move.getToY() - y) == 2)){
            return true;
        }
    }
    return false;
}
