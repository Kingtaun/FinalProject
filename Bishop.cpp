#include "Bishop.h"

Bishop::Bishop(Color color, int x, int y) : Piece(PieceType::BISHOP, color, x, y) {}

char Bishop::getSymbol() {
    if (color == Color::WHITE){
        return 'B';
    } else {
        return 'b';
    }
}

bool Bishop::isValidMove(Move move, Board board) {
    return false;
}