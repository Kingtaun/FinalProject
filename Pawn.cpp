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
    if (move.isCapture(board) != nullptr && move.isCapture(board)->getColor() != color){
    // Capture move
        if (move.getToX() == x + 1 || move.getToX() == x - 1){
            if (color == Color::WHITE && move.getToY() == y - 1){
                return true;

            } else if (color == Color::BLACK && move.getToY() == y + 1){
                return true;
            }
        }
    } else {
        // Normal move
        if (move.getToX() == x){
            if (color == Color::WHITE){
                if (move.getToY() == y - 1 && board.isPathClear(move)){
                    return true;

                } else if (move.getToY() == y - 2 && !hasMoved && board.isPathClear(move)){
                    return true;
                }

            } else if (color == Color::BLACK){
                if (move.getToY() == y + 1 && board.isPathClear(move)){
                    return true;

                } else if (move.getToY() == y + 2 && !hasMoved && board.isPathClear(move)){
                    return true;
                }
            }
        }
    }
    return false;
}