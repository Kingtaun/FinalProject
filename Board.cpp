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

    board[row][0] = Rook(color, 0, row);
    board[row][1] = Knight(color, 0, row);
    board[row][2] = Bishop(color, 0, row);
    board[row][3] = Queen(color, 0, row);
    board[row][4] = King(color, 0, row);
    board[row][5] = Bishop(color, 0, row);
    board[row][6] = Knight(color, 0, row);
    board[row][7] = Rook(color, 0, row);
}
void Board::fillPawnRow(Color color){
    int row = 1;
    if (color == Color::WHITE){
        row = 6;
    }

    for (int i = 0; i < 8; i++){
        board[row][i] = Pawn(color, i, row);
        std::cout << "Filling pawn at " << i << ", " << row << std::endl;
    }
}

void Board::printBoard(){
    for (int i = 0; i < 8; i++){
        for (int j = 0; j < 8; j++){
            std::cout << board[i][j].getSymbol() << " ";
            std::cout << "Printing piece at " << j << ", " << i << std::endl;
        }
    }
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