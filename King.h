#ifndef KING_H
#define KING_H
#include "Board.h"
#include "Move.h"

// Unique type of piece that moves one square in any direction and can castle.

class King : public Piece {
    public:
        King(Color color, int x, int y);

        char getSymbol() override;
        bool isValidMove(Move move, Board board) override;
};
#endif