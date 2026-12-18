#include "Game.h"
#include <iostream>

using namespace std;

Game::Game(Board board, bool playAgainstAI) : board(board), currentTurn(Color::WHITE), isRunning(true), playAgainstAI(playAgainstAI), ai(Color::BLACK, 3) {}

void Game::run(){
    while (isRunning){
        board.printBoard();
        if (isGameOver()){
            isRunning = false;
            if (board.isInCheck(currentTurn)){
                cout << "Checkmate! " << (currentTurn == Color::WHITE ? "Black wins!" : "White wins!") << endl;
            } else {
                cout << "Stalemate! The game is a draw." << endl;
            }
            return;
        }

        if (board.isInCheck(currentTurn)){
            cout << "Check!" << endl;
        }

        Move selectedMove(0, 0, 0, 0);
        bool isAITurn = false;
        if (playAgainstAI){
            if (currentTurn == ai.getColor()){
                isAITurn = true;
            }
        }

        if (isAITurn){
            cout << "Black (AI)'s turn:" << endl;
            if (!ai.getBestMove(board, selectedMove)){
                if (board.isInCheck(ai.getColor())) {
                    cout << "Checkmate! White wins!" << endl;
                } else {
                    cout << "Stalemate! The game is a draw." << endl;
                }
                isRunning = false;
                return;
            }

            Piece* selectedPiece = board.getPiece(selectedMove.getFromX(), selectedMove.getFromY());
            cout << "AI plays " << static_cast<char>('a' + selectedMove.getFromX()) << 8 - selectedMove.getFromY() << " to " << static_cast<char>('a' + selectedMove.getToX()) << 8 - selectedMove.getToY();
            if (selectedMove.isPromotion()){
                cout << " and promotes to ";
                if (selectedMove.getPromotionType() == PieceType::QUEEN){
                    cout << "a queen";
                } else if (selectedMove.getPromotionType() == PieceType::ROOK){
                    cout << "a rook";
                } else if (selectedMove.getPromotionType() == PieceType::BISHOP){
                    cout << "a bishop";
                } else if (selectedMove.getPromotionType() == PieceType::KNIGHT){
                    cout << "a knight";
                }
            }
            cout << "." << endl;
            if (!processTurn(selectedPiece, selectedMove)){
                cout << "AI generated an invalid move; stopping the game." << endl;
                isRunning = false;
                return;
            }
        } else {
            string turnName;
            if (currentTurn == Color::WHITE){
                turnName = "White";
            } else {
                turnName = "Black";
            }
            cout << turnName << "'s turn:" << endl;
            Piece* selectedPiece = getPieceFromInput();
            if (selectedPiece == nullptr){
                return;
            }
            if (!getMoveFromInput(selectedPiece, selectedMove)){
                if (!isRunning){
                    return;
                }
                continue;
            }
            if (!processTurn(selectedPiece, selectedMove)){
                continue;
            }
        }

        switchTurn();
    }
}

Piece* Game::getPieceFromInput(){
    string input;
    Piece* piece = nullptr;

    while (piece == nullptr){
        cout << "Enter the coordinates of the piece you want to move (e.g., e2), or 'q' to end the game: ";
        if (!(cin >> input)){
            isRunning = false;
            return nullptr;
        }

        if (input == "q"){
            isRunning = false;
            cout << "Quitting game." << endl;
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

bool Game::getMoveFromInput(Piece* piece, Move& move){
    string input;
    while (true){
        cout << "Enter the coordinates of the square you want to move to (e.g., e4), 'cancel' to reselect, or 'q' to end the game: ";
        if (!(cin >> input)){
            isRunning = false;
            return false;
        }

        if (input == "q"){
            isRunning = false;
            cout << "Quitting game." << endl;
            return false;
        }

        if (input == "cancel"){
            return false;
        }

        if (input.length() != 2 || input[0] < 'a' || input[0] > 'h' || input[1] < '1' || input[1] > '8'){
            cout << "Invalid input. Please enter a valid square (e.g., e4)." << endl;
            continue;
        }

        int x = input[0] - 'a';
        int y = 8 - (input[1] - '0');
        move = Move(piece->getX(), piece->getY(), x, y);

        bool needsPromotion = false;
        if (piece->getType() == PieceType::PAWN){
            if (piece->getColor() == Color::WHITE && y == 0){
                needsPromotion = true;
            } else if (piece->getColor() == Color::BLACK && y == 7){
                needsPromotion = true;
            }
        }

        if (needsPromotion){
            bool hasValidPromotionChoice = false;
            while (!hasValidPromotionChoice){
                cout << "Promote to queen, rook, bishop, or knight (or 'cancel'/'quit'): ";
                if (!(cin >> input)){
                    isRunning = false;
                    return false;
                }

                if (input == "queen"){
                    move.setPromotion(PieceType::QUEEN);
                    hasValidPromotionChoice = true;
                } else if (input == "rook"){
                    move.setPromotion(PieceType::ROOK);
                    hasValidPromotionChoice = true;
                } else if (input == "bishop"){
                    move.setPromotion(PieceType::BISHOP);
                    hasValidPromotionChoice = true;
                } else if (input == "knight"){
                    move.setPromotion(PieceType::KNIGHT);
                    hasValidPromotionChoice = true;
                } else if (input == "cancel"){
                    return false;
                } else if (input == "quit"){
                    isRunning = false;
                    cout << "Quitting game." << endl;
                    return false;
                } else {
                    cout << "Invalid choice. Enter queen, rook, bishop, or knight." << endl;
                }
            }
        }

        return true;
    }
}

bool Game::processTurn(Piece* piece, Move move){
    if (piece == nullptr || !piece->isValidMove(move, board)){
        cout << "Invalid move. Please try again." << endl;
        return false;

    }
    bool needsPromotion = false;
    if (piece->getType() == PieceType::PAWN){
        if (piece->getColor() == Color::WHITE && move.getToY() == 0){
            needsPromotion = true;
        } else if (piece->getColor() == Color::BLACK && move.getToY() == 7){
            needsPromotion = true;
        }
    }
    if (needsPromotion != move.isPromotion()){
        cout << "Pawn reached the final rank but no promotion was specified." << endl;
        return false;
    }

    if (!board.isMoveLegal(piece, move)){
        cout << "Move would put your king in check. Please try again." << endl;
        return false;
    }

    board.movePiece(piece, move);
    cout << "Move executed." << endl;
    return true;
}

void Game::switchTurn(){
    if (currentTurn == Color::WHITE){
        currentTurn = Color::BLACK;
    } else {
        currentTurn = Color::WHITE;
    }
}

bool Game::isGameOver(){
    return board.isCheckmate(currentTurn) || board.isStalemate(currentTurn);
}