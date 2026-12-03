#include "Pawn.h"

Pawn::Pawn(Color color, int x, int y) : Piece(PieceType::PAWN, color, x, y) {}

char Pawn::getSymbol() {
    if (color == Color::WHITE){
        return 'P';
    } else {
        return 'p';
    }
}

bool Pawn::isValidMove(Move move, Board board) {
    return false;
}