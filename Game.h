#include "AI.h"
#include "Board.h"
#include "Piece.h"
#include "Types.h"

// Runs the turn loop and keeps track of whose turn it is.

class Game {
    private:
        Board board;
        Color currentTurn;
        bool isRunning;
        AI ai;

    public:
        Game(Board board);

        void run();

        bool processTurn(Piece* piece, Move move);
        void switchTurn();

        Piece* getPieceFromInput();
        bool getMoveFromInput(Piece* piece, Move& move);

        bool isGameOver();
};