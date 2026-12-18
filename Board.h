#ifndef BOARD_H
#define BOARD_H
#include "Piece.h"
#include "Move.h"
#include "Types.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "King.h"
#include "Queen.h"
#include "Pawn.h"
#include <vector>

// Owns the pieces, executes moves, and answers questions about check, checkmate, and stalemate.

class Board {
    private:
        Piece* board[8][8] = {};
        std::vector<Move> moveHistory;

    public:
        struct MoveUndo {
            Piece* movedPiece;
            Piece* capturedPiece;
            bool movedPieceHadMoved;
            Piece* promotedPiece;
        };

        Board();

        void setupInitialPosition();
        void fillBackRow(Color color);
        void fillPawnRow(Color color);
        void printBoard();

        void movePiece(Piece* piece, Move move);
        MoveUndo makeMove(Move move);
        void undoMove(Move move, const MoveUndo& undo);
        bool isMoveLegal(Piece* piece, Move move);
        std::vector<Move> getLegalMoves(Color color);
        Piece* getPiece(int x, int y);

        bool isPathClear(Move move);
        bool isInCheck(Color color);
        bool isCheckmate(Color color);
        bool isStalemate(Color color);
};
#endif