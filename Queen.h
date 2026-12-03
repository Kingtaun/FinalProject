#ifndef QUEEN_H
#define QUEEN_H
#include "Board.h"
#include "Move.h"

// Unique type of piece that moves any distance in a straight line or diagonally.

class Queen : public Piece {
    public:
        Queen(Color color, int x, int y);

        char getSymbol() override;
        bool isValidMove(Move move, Board board) override;
};
#endif