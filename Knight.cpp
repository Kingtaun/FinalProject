#include "Knight.h"

Knight::Knight(Color color, int x, int y) : Piece(PieceType::KNIGHT, color, x, y) {}

char Knight::getSymbol() {
    if (color == Color::WHITE){
        return 'N';
    } else {
        return 'n';
    }
}

bool Knight::isValidMove(Move move, Board board) {
    return false;
}
