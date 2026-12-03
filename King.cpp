#include "King.h"

King::King(Color color, int x, int y) : Piece(PieceType::KING, color, x, y) {}

char King::getSymbol() {
    if (color == Color::WHITE){
        return 'K';
    } else {
        return 'k';
    }
}

bool King::isValidMove(Move move, Board board) {
    return false;
}