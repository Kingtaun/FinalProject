#ifndef PIECE_H
#define PIECE_H
#include "Types.h"

class Move;
class Board;

// Base class for every unique piece.

class Piece {
    protected:
        PieceType type;
        Color color;
        int x;
        int y;
        bool hasMoved = false;

    public:
        Piece(PieceType type, Color color, int x, int y);

        Color getColor();
        PieceType getType();

        int getX();
        int getY();
        void setPosition(int x, int y);

        bool getHasMoved();
        void setHasMoved(bool moved);

        char virtual getSymbol() = 0;
        bool virtual isValidMove(Move move, Board board) = 0;
};
#endif