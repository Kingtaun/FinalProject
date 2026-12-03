#ifndef KNIGHT_H
#define KNIGHT_H
#include "Board.h"
#include "Move.h"

// Unique type of piece that moves in an L shape and can jump over other pieces.

class Knight : public Piece {
    public:
        Knight(Color color, int x, int y);

        char getSymbol() override;
        bool isValidMove(Move move, Board board) override;
};
#endif