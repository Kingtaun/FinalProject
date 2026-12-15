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
    std::vector<Move> legalMoves = board.getLegalMoves(color);
    if (legalMoves.empty()){
        return false;
    }

    int bestScore = -SEARCH_INFINITY;
    int alpha = -SEARCH_INFINITY;
    int beta = SEARCH_INFINITY;

    for (Move move : legalMoves){
        Board::MoveUndo undo = board.makeMove(move);
        int score = minimax(board, oppositeColor(color), searchDepth - 1, alpha, beta, 1);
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
    if (legalMoves.empty()){
        if (board.isInCheck(sideToMove)){
            return sideToMove == color ? -MATE_SCORE + ply : MATE_SCORE - ply;
        }
        return 0;
    }

    if (depth == 0){
        return evaluate(board);
    }

    bool maximizing = sideToMove == color;
    int bestScore = maximizing ? -SEARCH_INFINITY : SEARCH_INFINITY;

    for (Move move : legalMoves){
        Board::MoveUndo undo = board.makeMove(move);
        int score = minimax(board, oppositeColor(sideToMove), depth - 1, alpha, beta, ply + 1);
        board.undoMove(move, undo);

        if (maximizing){
            bestScore = std::max(bestScore, score);
            alpha = std::max(alpha, bestScore);
        } else {
            bestScore = std::min(bestScore, score);
            beta = std::min(beta, bestScore);
        }

        if (alpha >= beta){
            break;
        }
    }

    return bestScore;
}
