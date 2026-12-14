#include "BoardGame_Framework.h"
#include "Infinity_Game.h"
#include "Numerical_Game #9.h"
#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_tic_tac_toe.h"
#include <iostream>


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
int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Numerical Tic Tac Toe (3x3)\n"
            << "2. infinity X-O\n "
            <<"3. Misere Tic Tac Toe\n"
            <<"4. Diamond Tic Tac Toe\n "
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {  
        case 1:
            playNumericalTicTacToe();
            break;
        case 2:
            play_infinity();
            break;
        case 3:
            play_misere();
            break;
        case 4:
            play_diamond();
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}