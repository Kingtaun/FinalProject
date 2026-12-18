#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include "Board.h"

namespace {
    bool isPromotionMove(Piece* piece, int toY){
        if (piece == nullptr || piece->getType() != PieceType::PAWN){
            return false;
        }

        if (piece->getColor() == Color::WHITE && toY == 0){
            return true;
        }
        if (piece->getColor() == Color::BLACK && toY == 7){
            return true;
        }
        return false;
    }

    Piece* createPromotedPiece(PieceType type, Color color, int x, int y){
        if (type == PieceType::QUEEN){
            return new Queen(color, x, y);
        }
        if (type == PieceType::ROOK){
            return new Rook(color, x, y);
        }
        if (type == PieceType::BISHOP){
            return new Bishop(color, x, y);
        }
        if (type == PieceType::KNIGHT){
            return new Knight(color, x, y);
        }

        throw std::invalid_argument("A pawn can only promote to a queen, rook, bishop, or knight.");
    }
}

Board::Board(){
    setupInitialPosition();
}


void Board::setupInitialPosition(){
    fillBackRow(Color::BLACK);
    fillPawnRow(Color::BLACK);
    
    fillBackRow(Color::WHITE);
    fillPawnRow(Color::WHITE);
}

void Board::fillBackRow(Color color){
    int row = 0;
    if (color == Color::WHITE){
        row = 7;
    }

    board[row][0] = new Rook(color, 0, row);
    board[row][1] = new Knight(color, 1, row);
    board[row][2] = new Bishop(color, 2, row);
    board[row][3] = new Queen(color, 3, row);
    board[row][4] = new King(color, 4, row);
    board[row][5] = new Bishop(color, 5, row);
    board[row][6] = new Knight(color, 6, row);
    board[row][7] = new Rook(color, 7, row);
}
void Board::fillPawnRow(Color color){
    int row = 1;
    if (color == Color::WHITE){
        row = 6;
    }

    for (int i = 0; i < 8; i++){
        board[row][i] = new Pawn(color, i, row);
    }
}

void Board::printBoard(){
    std::cout << "\n\n";
    std::cout << "    a b c d e f g h" << std::endl;
    std::cout << "   ----------------" << std::endl;
    for (int i = 0; i < 8; i++){
        std::cout << 8 - i << " ";
        std::cout << "| ";
        for (int j = 0; j < 8; j++){
            if (board[i][j] != nullptr){
                std::cout << board[i][j]->getSymbol() << " ";

            } else {
                std::cout << ". ";

            }
        }
        std::cout << std::endl;
    }
    std::cout << "\n\n";
}

void Board::movePiece(Piece* piece, Move move){
    bool needsPromotion = isPromotionMove(piece, move.getToY());
    if (needsPromotion != move.isPromotion()){
        throw std::invalid_argument("A pawn reaching the final rank must promote, and only pawns can promote.");
    }

    if (needsPromotion){
        Piece* promotedPiece = createPromotedPiece(move.getPromotionType(), piece->getColor(), move.getToX(), move.getToY());
        piece->setPosition(move.getToX(), move.getToY());
        board[move.getToY()][move.getToX()] = promotedPiece;
        board[move.getFromY()][move.getFromX()] = nullptr;
        return;
    }

    piece->setPosition(move.getToX(), move.getToY());
    board[move.getToY()][move.getToX()] = piece;
    board[move.getFromY()][move.getFromX()] = nullptr;
}

Board::MoveUndo Board::makeMove(Move move){
    int fromX = move.getFromX();
    int fromY = move.getFromY();
    int toX = move.getToX();
    int toY = move.getToY();

    if (fromX < 0 || fromX >= 8 || fromY < 0 || fromY >= 8 ||
        toX < 0 || toX >= 8 || toY < 0 || toY >= 8){
        throw std::invalid_argument("Move coordinates are outside the board.");
    }

    Piece* piece = board[fromY][fromX];
    Piece* capturedPiece = board[toY][toX];
    if (piece == nullptr || (capturedPiece != nullptr && capturedPiece->getColor() == piece->getColor())){
        throw std::invalid_argument("Move does not describe a legal capture or move.");
    }

    bool needsPromotion = isPromotionMove(piece, toY);
    if (needsPromotion != move.isPromotion()){
        throw std::invalid_argument("Pawn reached the final rank but no promotion was specified.");
    }

    Piece* promotedPiece = nullptr;
    if (needsPromotion){
        promotedPiece = createPromotedPiece(move.getPromotionType(), piece->getColor(), toX, toY);
    }

    MoveUndo undo = {piece, capturedPiece, piece->getHasMoved(), promotedPiece};
    board[fromY][fromX] = nullptr;
    piece->setPosition(toX, toY);
    if (promotedPiece != nullptr){
        board[toY][toX] = promotedPiece;
    } else {
        board[toY][toX] = piece;
    }
    return undo;
}

void Board::undoMove(Move move, const MoveUndo& undo){
    int fromX = move.getFromX();
    int fromY = move.getFromY();
    int toX = move.getToX();
    int toY = move.getToY();

    if (undo.promotedPiece != nullptr){
        delete undo.promotedPiece;
    }

    board[fromY][fromX] = undo.movedPiece;
    board[toY][toX] = undo.capturedPiece;
    undo.movedPiece->setPosition(fromX, fromY);
    undo.movedPiece->setHasMoved(undo.movedPieceHadMoved);
}

bool Board::isMoveLegal(Piece* piece, Move move){
    int fromX = move.getFromX();
    int fromY = move.getFromY();
    int toX = move.getToX();
    int toY = move.getToY();

    if (piece == nullptr || fromX < 0 || fromX >= 8 || fromY < 0 || fromY >= 8 || toX < 0 || toX >= 8 || toY < 0 || toY >= 8 || board[fromY][fromX] != piece || (board[toY][toX] != nullptr && board[toY][toX]->getColor() == piece->getColor())){
        return false;
    }

    bool hadMoved = piece->getHasMoved();
    Piece* capturedPiece = board[toY][toX];

    board[fromY][fromX] = nullptr;
    board[toY][toX] = piece;
    piece->setPosition(toX, toY);

    bool isLegal = !isInCheck(piece->getColor());

    piece->setPosition(fromX, fromY);
    piece->setHasMoved(hadMoved);
    board[toY][toX] = capturedPiece;
    board[fromY][fromX] = piece;

    return isLegal;
}

std::vector<Move> Board::getLegalMoves(Color color){
    std::vector<Move> legalMoves;

    for (int fromY = 0; fromY < 8; fromY++){
        for (int fromX = 0; fromX < 8; fromX++){
            Piece* piece = board[fromY][fromX];
            if (piece == nullptr || piece->getColor() != color){
                continue;
            }

            for (int toY = 0; toY < 8; toY++){
                for (int toX = 0; toX < 8; toX++){
                    Move move(fromX, fromY, toX, toY);
                    if (piece->isValidMove(move, *this) && isMoveLegal(piece, move)){
                        if (isPromotionMove(piece, toY)){
                            Move queenPromotion(fromX, fromY, toX, toY);
                            queenPromotion.setPromotion(PieceType::QUEEN);
                            legalMoves.push_back(queenPromotion);

                            Move rookPromotion(fromX, fromY, toX, toY);
                            rookPromotion.setPromotion(PieceType::ROOK);
                            legalMoves.push_back(rookPromotion);

                            Move bishopPromotion(fromX, fromY, toX, toY);
                            bishopPromotion.setPromotion(PieceType::BISHOP);
                            legalMoves.push_back(bishopPromotion);

                            Move knightPromotion(fromX, fromY, toX, toY);
                            knightPromotion.setPromotion(PieceType::KNIGHT);
                            legalMoves.push_back(knightPromotion);
                        } else {
                            legalMoves.push_back(move);
                        }
                    }
                }
            }
        }
    }

    return legalMoves;
}

Piece* Board::getPiece(int x, int y){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            if (board[i][j] != nullptr && board[i][j]->getX() == x && board[i][j]->getY() == y){
                return board[i][j];
            }
        }
    }
    return nullptr;
}


bool Board::isPathClear(Move move){
    int fromX = move.getFromX();
    int fromY = move.getFromY();

    int toX = move.getToX();
    int toY = move.getToY();

    int deltaX = toX - fromX;
    int deltaY = toY - fromY;

    if ((deltaX == 0 && deltaY == 0) || (deltaX != 0 && deltaY != 0 && std::abs(deltaX) != std::abs(deltaY))){
        return false;
    }

    int stepX;
    int stepY;

    if (deltaX > 0){
        stepX = 1;

    } else if (deltaX < 0){
        stepX = -1;

    } else {
        stepX = 0;
    }

    if (deltaY > 0){
        stepY = 1;

    } else if (deltaY < 0){
        stepY = -1;

    } else {
        stepY = 0;
    }

    int x = fromX + stepX;
    int y = fromY + stepY;

    while (!(x == toX && y == toY)) {
        if (getPiece(x, y) != nullptr) {
            return false;
        }
        x += stepX;
        y += stepY;
    }
    return true;
}

bool Board::isInCheck(Color color){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            if (board[i][j] != nullptr && board[i][j]->getType() == PieceType::KING && board[i][j]->getColor() == color){
                // Check if the king is under attack
                for (int k = 0; k < 8; k++){
                    for (int l = 0; l < 8; l++){
                        if (board[k][l] != nullptr && board[k][l]->getColor() != color){
                            Move move(l, k, j, i);
                            if (board[k][l]->isValidMove(move, *this)){
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

bool Board::isCheckmate(Color color){
    return isInCheck(color) && getLegalMoves(color).empty();
}

bool Board::isStalemate(Color color){
    return !isInCheck(color) && getLegalMoves(color).empty();
}