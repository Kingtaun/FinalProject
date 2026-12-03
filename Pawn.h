#ifndef PAWN_H
#define PAWN_H
#include "Board.h"
#include "Move.h"

// Unqique type of piece that moves forward either one or 2 squares, captures diagonally, and can promote.

class Pawn : public Piece {
    public:
        Pawn(Color color, int x, int y);

        char getSymbol() override;
        bool isValidMove(Move move, Board board) override;
};

#endif