#ifndef BISHOP_H
#define BISHOP_H
#include "Board.h"
#include "Move.h"

// Unique type of piece that moves any distance diagonally.

class Bishop : public Piece {
    public:
        Bishop(Color color, int x, int y);

        char getSymbol() override;
        bool isValidMove(Move move, Board board) override;
};
#endif