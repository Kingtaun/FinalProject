#include "Game.h"
#include <iostream>

using namespace std;

Game::Game(Board board){
    this->board = board;
    this->currentTurn = Color::WHITE;
    this->isRunning = true;
}

void Game::run(){
    while (isRunning){
        Piece* selectedPiece = nullptr;
        Move selectedMove = Move(0,0,0,0);
        board.printBoard();
        if (currentTurn == Color::WHITE){
            cout << "White's turn:" << endl;
            selectedPiece = getPieceFromInput();
            if (selectedPiece == nullptr){
                return;
            }
            selectedMove = getMoveFromInput(selectedPiece);
            if (!isRunning){
                return;
            }
            if (!processTurn(selectedPiece, selectedMove)){
                continue;
            }
            if (board.isInCheck(currentTurn)){
                cout << "Check!" << endl;
            }
            switchTurn();

        } else {
            cout << "Black's turn:" << endl;
            selectedPiece = getPieceFromInput();
            if (selectedPiece == nullptr){
                return;
            }
            selectedMove = getMoveFromInput(selectedPiece);
            if (!isRunning){
                return;
            }
            if (!processTurn(selectedPiece, selectedMove)){
                continue;
            }
            if (board.isInCheck(currentTurn)){
                cout << "Check!" << endl;
            }
            switchTurn();
        }
        if (isGameOver()){
            isRunning = false;
        }
    }
}

Piece* Game::getPieceFromInput(){
    string input;
    Piece* piece = nullptr;

    while (piece == nullptr){
        cout << "Enter the coordinates of the piece you want to move (e.g., e2): ";
        if (!(cin >> input)){
            isRunning = false;
            return nullptr;
        }

        if (input.length() != 2 || input[0] < 'a' || input[0] > 'h' || input[1] < '1' || input[1] > '8'){
            cout << "Invalid input. Please enter a valid square (e.g., e2)." << endl;
            continue;
        }

        int x = input[0] - 'a';
        int y = 8 - (input[1] - '0');
        piece = board.getPiece(x, y);

        if (piece == nullptr){
            cout << "No piece at that square. Please select a valid piece." << endl;
            continue;
        }

        if (piece->getColor() != currentTurn){
            cout << "You can only move your own pieces. Please select a valid piece." << endl;
            piece = nullptr;
        }
    }
    return piece;
}

Move Game::getMoveFromInput(Piece* piece){
    string input;
    while (true){
        cout << "Enter the coordinates of the square you want to move to (e.g., e4): ";
        if (!(cin >> input)){
            isRunning = false;
            return Move(0,0,0,0);
        }

        if (input.length() != 2 ||
            input[0] < 'a' || input[0] > 'h' ||
            input[1] < '1' || input[1] > '8'){
            cout << "Invalid input. Please enter a valid square (e.g., e4)." << endl;
            continue;
        }

        int x = input[0] - 'a';
        int y = 8 - (input[1] - '0');
        return Move(piece->getX(), piece->getY(), x, y);
    }
}

bool Game::processTurn(Piece* piece, Move move){
    if (!piece->isValidMove(move, board)){
        cout << "Invalid move. Please try again." << endl;
        return false;

    } else {
        board.movePiece(piece, move);
        cout << "Move executed." << endl;
        return true;
    }
}

void Game::switchTurn(){
    if (currentTurn == Color::WHITE){
        currentTurn = Color::BLACK;
    } else {
        currentTurn = Color::WHITE;
    }
}

bool Game::isGameOver(){
    return false;
}