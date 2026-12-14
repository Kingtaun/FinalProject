#include <iostream>
#include "Game.h"
#include "Board.h"

int main (){
    Board board = Board();
    Game game = Game(board);
    game.run();

    return 0;
}