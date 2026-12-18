#include "AI.h"
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace {
    const int MATE_SCORE = 100000;
    const int SEARCH_INFINITY = 1000000;

    Color oppositeColor(Color color){
        return color == Color::WHITE ? Color::BLACK : Color::WHITE;
    }

    int pieceValue(PieceType type){
        switch (type){
            case PieceType::PAWN:
                return 100;
            case PieceType::KNIGHT:
                return 320;
            case PieceType::BISHOP:
                return 330;
            case PieceType::ROOK:
                return 500;
            case PieceType::QUEEN:
                return 900;
            case PieceType::KING:
                return 0;
        }
        return 0;
    }
}

AI::AI(Color color, int searchDepth) : color(color), searchDepth(searchDepth){
    if (searchDepth < 1){
        throw std::invalid_argument("AI search depth must be positive.");
    }
}

Color AI::getColor() const{
    return color;
}

bool AI::getBestMove(Board& board, Move& bestMove){
    // Find every move the AI is allowed to make in the current position.
    std::vector<Move> legalMoves = board.getLegalMoves(color);
    if (legalMoves.empty()){
        return false;
    }

    // Each root move is simulated, scored, and undone before the next move
    // is tried. bestScore keeps the highest score found for the AI.
    int bestScore = -SEARCH_INFINITY;
    int alpha = -SEARCH_INFINITY;
    int beta = SEARCH_INFINITY;

    for (Move move : legalMoves){
        // Temporarily make this AI move so minimax can search the resulting
        // position. The opponent is now the side to move.
        Board::MoveUndo undo = board.makeMove(move);
        int score = minimax(board, oppositeColor(color), searchDepth - 1, alpha, beta, 1);

        // Restore the board so the next root move starts from the original
        // position. The undo does not change the returned score.
        board.undoMove(move, undo);

        if (score > bestScore){
            bestScore = score;
            bestMove = move;
        }
        alpha = std::max(alpha, bestScore);
    }

    return true;
}

int AI::evaluate(Board& board){
    // This is the score of a final, depth-limited board position.
    // AI pieces add points and opponent pieces subtract points.
    int score = 0;
    for (int y = 0; y < 8; y++){
        for (int x = 0; x < 8; x++){
            Piece* piece = board.getPiece(x, y);
            if (piece == nullptr){
                continue;
            }

            int value = pieceValue(piece->getType());
            score += piece->getColor() == color ? value : -value;
        }
    }
    return score;
}

int AI::minimax(Board& board, Color sideToMove, int depth, int alpha, int beta, int ply){
    std::vector<Move> legalMoves = board.getLegalMoves(sideToMove);

    // Checkmate and stalemate stop the search immediately. Checkmate is scored
    // relative to the AI: positive for an opponent loss, negative for an AI loss.
    if (legalMoves.empty()){
        if (board.isInCheck(sideToMove)){
            return sideToMove == color ? -MATE_SCORE + ply : MATE_SCORE - ply;
        }
        return 0;
    }

    // The search horizon is reached. Instead of looking at another move,
    // estimate this final board position using the piece values.
    if (depth == 0){
        return evaluate(board);
    }

    // Alternate goals: the AI maximizes, while the opponent minimizes.
    bool maximizing = sideToMove == color;
    int bestScore = maximizing ? -SEARCH_INFINITY : SEARCH_INFINITY;

    for (Move move : legalMoves){
        // Make one move, search the deeper board, then undo the move.
        // A lower depth means this branch is closer to the search horizon.
        Board::MoveUndo undo = board.makeMove(move);
        int score = minimax(board, oppositeColor(sideToMove), depth - 1, alpha, beta, ply + 1);
        board.undoMove(move, undo);

        // The child score returned above is used here to update this node.
        // Maximizing nodes keep the highest child score; minimizing nodes keep
        // the lowest. This is how scores work backward through the search tree.
        if (maximizing){
            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
        } else {
            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
        }

        // Alpha-beta pruning: this branch cannot affect the final choice if
        // the best score guaranteed to the maximizing player is no longer
        // less than the best score guaranteed to the minimizing player.
        if (alpha >= beta){
            break;
        }
    }

    return bestScore;
}
