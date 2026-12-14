#include "Rook.h"

Rook::Rook(Color color, int x, int y) : Piece(PieceType::ROOK, color, x, y) {}

char Rook::getSymbol() {
    if (color == Color::WHITE){
        return 'R';
    } else {
        return 'r';
    }
}

bool Rook::isValidMove(Move move, Board board) {
    if (board.isPathClear(move)){
        if (move.isCapture(board) != nullptr && move.isCapture(board)->getColor() != color){
            if (move.getToX() == x || move.getToY() == y){
                return true;
            }
        } else if (move.isCapture(board) == nullptr){
            if (move.getToX() == x || move.getToY() == y){
                return true;
            }
        }
    }
    return false;
}

