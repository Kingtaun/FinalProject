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
        bool playAgainstAI;
        AI ai;

    public:
        Game(Board board, bool playAgainstAI);

        void run();

        bool processTurn(Piece* piece, Move move);
        void switchTurn();

        Piece* getPieceFromInput();
        bool getMoveFromInput(Piece* piece, Move& move);

        bool isGameOver();
};