#include <iostream>
#include "Board.h"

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
    board[row][1] = new Knight(color, 0, row);
    board[row][2] = new Bishop(color, 0, row);
    board[row][3] = new Queen(color, 0, row);
    board[row][4] = new King(color, 0, row);
    board[row][5] = new Bishop(color, 0, row);
    board[row][6] = new Knight(color, 0, row);
    board[row][7] = new Rook(color, 0, row);
}
void Board::fillPawnRow(Color color){
    int row = 1;
    if (color == Color::WHITE){
        row = 6;
    }

    for (int i = 0; i < 8; i++){
        board[row][i] = new Pawn(color, i, row);
        // std::cout << "Filling pawn at " << i << ", " << row << std::endl;
    }
}

void Board::printBoard(){
    std::cout << "\n\n";
    for (int i = 0; i < 8; i++){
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

bool Board::movePiece(Move move){
    return false;
}
// Piece* Board::getPiece(int x, int y){

// }


bool Board::isPathClear(Move move){
    return false;
}
bool Board::isInCheck(Color color){
    return false;
}
bool Board::isCheckmate(Color color){
    return false;
}
bool Board::isStalemate(Color color){
    return false;
}