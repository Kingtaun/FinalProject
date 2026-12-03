#include "Queen.h"

Queen::Queen(Color color, int x, int y) : Piece(PieceType::QUEEN, color, x, y) {}

char Queen::getSymbol() {
    if (color == Color::WHITE){
        return 'Q';
    } else {
        return 'q';
    }
}

bool Queen::isValidMove(Move move, Board board) {
    return false;
}