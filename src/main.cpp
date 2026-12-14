#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_Game.h"
#include "WordGame.h"
#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_tic_tac_toe.h"
#include "FourbyFour_Game7.h"
#include "Pyramid_Game#8.h"
#include "Numerical_Game #9.h"
#include "Infinity_Game.h"
#include "MemoryTicTacToe.h"
#include <iostream>


void playSUS(){
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playFourInARow(){
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playFiveByFive(){
    auto ui = std::make_shared<FiveByFiveConsoleUI>();
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playWord(){
    auto ui = std::make_shared<WordConsoleUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere() {
    auto ui = std::make_shared<bgf::MisereUI>();
    auto board = std::make_shared<bgf::MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond() {
    auto ui = std::make_shared<bgf::DiamondUI>();
    auto board = std::make_shared<bgf::DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playFourByFour() {
    auto ui = std::make_shared<FourByFourUI>();
    auto board = std::make_shared<FourbyFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playPyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playNumericalTicTacToe(){
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<game_2_UI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void playMemoryTicTacToe() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. SUS\n"
            << "2. Four-in-a-row\n "
            << "3. 5x5 Tic Tac Toe\n"
            << "4. Word Tic Tac Toe\n"
            << "5. Misere Tic Tac Toe\n"
            << "6. Diamond Tic Tac Toe\n "
            << "7. 4x4 Tic Tac Toe\n"
            << "8. Pyramid Tic Tac Toe\n"
            << "9. Numerical Tic Tac Toe\n"
            << "10. infinity X-O\n "
            << "11. Memory Tic Tac Toe\n"
            << "0. Exit\n";

        int choice;

        while (true) {
            std::cout << "Choose a game: ";

            if (std::cin >> choice && choice >= 0 && choice <= 4) {
                break;
            }
            std::cout << "Invalid choice. Please try again.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (choice == 0) break;

        switch (choice) {  
        case 1:
            playSUS();
            break;
        case 2:
            playFourInARow();
            break;
        case 3:
            playFiveByFive();
            break;
        case 4:
            playWord();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_diamond();
            break;
        case 7:
            playFourByFour();
            break;
        case 8:
            playPyramid();
            break;
        case 9:
            playNumericalTicTacToe();
            break;
        case 10:
            play_infinity();
            break;
        case 11:
            playMemoryTicTacToe();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}