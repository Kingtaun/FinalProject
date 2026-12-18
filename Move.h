#ifndef MOVE_H
#define MOVE_H
#include "Types.h"
#include "Piece.h"
#include "Board.h"

// Describes a single move, its start and end squares, and any promotion or capture.

class Move {
    private:
        int fromX;
        int fromY;
        int toX;
        int toY;

        bool promotion;
        PieceType promotionType;
        Piece* capturedPiece = nullptr;

    public:
        Move(int fromX, int fromY, int toX, int toY);

        int getFromX();
        int getFromY();
        int getToX();
        int getToY();

        bool isPromotion();
        void setPromotion(PieceType type);
        PieceType getPromotionType();

        Piece* isCapture(Board board);
};
#endif