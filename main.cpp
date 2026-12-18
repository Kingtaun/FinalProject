#include <iostream>
#include <string>
#include "Game.h"
#include "Board.h"

int main (){
    bool playAgainstAI = false;
    bool isValidChoice = false;
    std::string choice;

    while (!isValidChoice){
        std::cout << "Would you like to play against the bot? (y/n): ";
        if (!(std::cin >> choice)){
            return 1;
        }

        if (choice == "y" || choice == "Y"){
            playAgainstAI = true;
            isValidChoice = true;
        } else if (choice == "n" || choice == "N"){
            playAgainstAI = false;
            isValidChoice = true;
        } else {
            std::cout << "Invalid choice. Please enter y or n." << std::endl;
        }
    }

    Board board = Board();
    Game game = Game(board, playAgainstAI);
    game.run();

    return 0;
}