#ifndef AI_H
#define AI_H

#include "Board.h"

class AI {
    private:
        Color color;
        int searchDepth;

        int evaluate(Board& board);
        int minimax(Board& board, Color sideToMove, int depth, int alpha, int beta, int ply);

    public:
        AI(Color color, int searchDepth);

        Color getColor() const;
        bool getBestMove(Board& board, Move& bestMove);
};

#endif
