#include "Game.h"

Game::Game(){
    board = Board();
    currentTurn = Color::WHITE;
    isRunning = true;
}

void Game::run(){
    // Logic for the game loop here
}

void Game::processTurn(){
    
}

void Game::switchTurn(){

}

bool Game::isGameOver(){
    return false;
}